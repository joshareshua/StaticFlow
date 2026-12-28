#include "staticflow/spsc_queue.hpp"
#include "staticflow/policies.hpp"

#include <algorithm>
#include <cstdint>
#include <cstdlib>
#include <deque>
#include <iostream>
#include <random>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

#ifdef NDEBUG
#error "randomized tests require assertions; configure a build without NDEBUG"
#endif

namespace {

struct Failure {
    std::uint64_t seed = 0;
    std::vector<std::string> history;
    std::string message;
};

[[noreturn]] void fail(const Failure& failure) {
    std::cerr << "randomized failure seed=" << failure.seed << "\n";
    std::cerr << failure.message << "\n";
    std::cerr << "history:\n";
    for (const std::string& line : failure.history) {
        std::cerr << "  " << line << "\n";
    }
    std::abort();
}

void check(bool condition, Failure& failure, const std::string& message) {
    if (!condition) {
        failure.message = message;
        fail(failure);
    }
}

struct Counted {
    static int constructed;
    static int destroyed;
    int value = 0;

    Counted() { ++constructed; }
    explicit Counted(int v) : value(v) { ++constructed; }
    Counted(const Counted& other) : value(other.value) { ++constructed; }
    Counted(Counted&& other) noexcept : value(other.value) {
        other.value = -1;
        ++constructed;
    }
    Counted& operator=(const Counted&) = default;
    Counted& operator=(Counted&&) = default;
    ~Counted() { ++destroyed; }
};

int Counted::constructed = 0;
int Counted::destroyed = 0;

struct ThrowOn {
    static int throw_on;
    int value = 0;
    explicit ThrowOn(int v) : value(v) {
        if (v == throw_on) {
            throw std::runtime_error("inject");
        }
    }
    ThrowOn(const ThrowOn&) = default;
    ThrowOn& operator=(const ThrowOn&) = default;
};

int ThrowOn::throw_on = -1;

template<typename Queue>
void run_int_model(std::uint64_t seed, int steps) {
    Failure failure;
    failure.seed = seed;
    Queue queue;
    std::deque<int> model;
    std::mt19937_64 rng(seed);
    std::uniform_int_distribution<int> op_dist(0, 6);
    std::uniform_int_distribution<int> value_dist(0, 1000);
    std::uniform_int_distribution<int> batch_dist(0, 8);

    auto record = [&](const std::string& line) {
        failure.history.push_back(line);
    };

    std::cout << "randomized seed=" << seed
              << " storage=" << Queue::storage_size
              << " cached=" << Queue::uses_cached_index
              << " padded=" << Queue::uses_padded_layout
              << " seq=" << Queue::uses_sequential_consistency
              << " batch=" << Queue::default_batch_size
              << " steps=" << steps << "\n";

    for (int step = 0; step < steps; ++step) {
        const int op = op_dist(rng);
        if (op == 0 || op == 1) {
            const int value = value_dist(rng);
            const bool pushed = (op == 0) ? queue.try_push(value) : queue.try_emplace(value);
            const bool model_can = model.size() < queue.capacity();
            std::ostringstream line;
            line << (op == 0 ? "try_push " : "try_emplace ") << value
                 << " -> " << pushed;
            record(line.str());
            check(pushed == model_can, failure, "push success disagrees with model");
            if (pushed) {
                model.push_back(value);
            }
        } else if (op == 2) {
            int observed = -7;
            const bool popped = queue.try_pop(observed);
            std::ostringstream line;
            line << "try_pop -> " << popped << " value=" << observed;
            record(line.str());
            if (model.empty()) {
                check(!popped, failure, "try_pop succeeded on empty model");
                check(observed == -7, failure, "failed try_pop modified output");
            } else {
                check(popped, failure, "try_pop failed on nonempty model");
                check(observed == model.front(), failure, "try_pop FIFO mismatch");
                model.pop_front();
            }
        } else if (op == 3) {
            int* front = queue.front();
            record(front == nullptr ? "front -> empty" : "front -> value");
            if (model.empty()) {
                check(front == nullptr, failure, "front saw element on empty model");
            } else {
                check(front != nullptr, failure, "front missed live element");
                check(*front == model.front(), failure, "front FIFO mismatch");
                queue.pop();
                model.pop_front();
                record("pop");
            }
        } else if (op == 4) {
            const int count = batch_dist(rng);
            std::vector<int> values(static_cast<std::size_t>(count));
            for (int& value : values) {
                value = value_dist(rng);
            }
            const std::size_t pushed = queue.try_push_batch(
                values.begin(), values.end(), static_cast<std::size_t>(count));
            std::size_t accepted = 0;
            while (accepted < values.size() && model.size() < queue.capacity()) {
                model.push_back(values[accepted]);
                ++accepted;
            }
            std::ostringstream line;
            line << "try_push_batch count=" << count << " -> " << pushed;
            record(line.str());
            check(pushed == accepted, failure, "batch push count disagrees with model");
        } else if (op == 5 || op == 6) {
            const std::size_t max_count = (op == 6)
                ? Queue::default_batch_size
                : static_cast<std::size_t>(batch_dist(rng));
            std::vector<int> observed;
            const std::size_t consumed = (op == 6)
                ? queue.consume_batch([&](int& value) { observed.push_back(value); })
                : queue.consume_batch(max_count, [&](int& value) {
                    observed.push_back(value);
                });
            std::ostringstream line;
            line << "consume_batch max=" << max_count << " -> " << consumed;
            record(line.str());
            check(consumed == observed.size(), failure, "consume count mismatch");
            for (int value : observed) {
                check(!model.empty(), failure, "consume produced extra element");
                check(value == model.front(), failure, "consume FIFO mismatch");
                model.pop_front();
            }
            const std::size_t expected = std::min(max_count, model.size() + consumed);
            check(consumed == expected, failure, "consume count disagrees with model");
        }

        check(model.size() <= queue.capacity(), failure, "model exceeded capacity");
        if (!model.empty()) {
            int* front = queue.front();
            check(front != nullptr, failure, "queue empty while model nonempty");
            check(*front == model.front(), failure, "post-op front mismatch");
        } else {
            check(queue.front() == nullptr, failure, "queue nonempty while model empty");
        }
    }

    while (!model.empty()) {
        int value = -1;
        check(queue.try_pop(value), failure, "drain failed");
        check(value == model.front(), failure, "drain FIFO mismatch");
        model.pop_front();
    }
    check(queue.front() == nullptr, failure, "queue not empty after drain");
}

void run_lifetime(std::uint64_t seed, int steps) {
    Failure failure;
    failure.seed = seed;
    Counted::constructed = 0;
    Counted::destroyed = 0;
    {
        staticflow::spsc_queue<Counted, staticflow::capacity<5>> queue;
        std::deque<int> model;
        std::mt19937_64 rng(seed);
        std::uniform_int_distribution<int> coin(0, 1);
        std::uniform_int_distribution<int> value_dist(1, 50);
        std::cout << "lifetime seed=" << seed << " steps=" << steps << "\n";
        for (int step = 0; step < steps; ++step) {
            if (coin(rng) == 0) {
                Counted item{value_dist(rng)};
                if (queue.try_push(std::move(item))) {
                    model.push_back(item.value == -1 ? 0 : 0);
                    model.back() = 1;
                }
            } else {
                Counted out;
                if (queue.try_pop(out)) {
                    check(!model.empty(), failure, "lifetime pop on empty model");
                    model.pop_front();
                }
            }
            const int live = Counted::constructed - Counted::destroyed;
            check(live >= static_cast<int>(model.size()), failure,
                "lifetime accounting dropped below live queue objects");
        }
        while (queue.front() != nullptr) {
            queue.pop();
        }
    }
    check(Counted::constructed == Counted::destroyed, failure,
        "lifetime constructed/destroyed mismatch");
}

void run_exceptions(std::uint64_t seed, int steps) {
    Failure failure;
    failure.seed = seed;
    staticflow::spsc_queue<ThrowOn, staticflow::capacity<5>> queue;
    std::deque<int> model;
    std::mt19937_64 rng(seed);
    std::uniform_int_distribution<int> op_dist(0, 2);
    std::uniform_int_distribution<int> value_dist(1, 20);
    std::cout << "exception seed=" << seed << " steps=" << steps << "\n";

    for (int step = 0; step < steps; ++step) {
        const int op = op_dist(rng);
        if (op == 0) {
            std::vector<int> values{value_dist(rng), value_dist(rng), value_dist(rng)};
            ThrowOn::throw_on = (value_dist(rng) % 4 == 0) ? values[1] : -1;
            std::size_t built = 0;
            bool threw = false;
            try {
                built = queue.try_push_batch(values.begin(), values.end(), 3);
            } catch (const std::runtime_error&) {
                threw = true;
            }
            std::ostringstream line;
            line << "push_batch throw_on=" << ThrowOn::throw_on
                 << " threw=" << threw << " built=" << built;
            failure.history.push_back(line.str());
            if (!threw) {
                for (std::size_t i = 0; i < built; ++i) {
                    model.push_back(values[i]);
                }
            } else {
                std::size_t prefix = 0;
                while (prefix < values.size() && values[prefix] != ThrowOn::throw_on
                    && model.size() + prefix < queue.capacity()) {
                    ++prefix;
                }
                if (prefix < values.size() && values[prefix] == ThrowOn::throw_on
                    && model.size() + prefix < queue.capacity()) {
                    for (std::size_t i = 0; i < prefix; ++i) {
                        model.push_back(values[i]);
                    }
                } else {
                    // Construction of a later value may not have been reached
                    // because the queue filled first.
                    std::size_t accepted = 0;
                    while (accepted < values.size()
                        && model.size() < queue.capacity()
                        && values[accepted] != ThrowOn::throw_on) {
                        model.push_back(values[accepted]);
                        ++accepted;
                    }
                }
            }
            ThrowOn::throw_on = -1;
        } else if (op == 1) {
            const int throw_value = (value_dist(rng) % 3 == 0 && !model.empty())
                ? model.front()
                : -1;
            bool threw = false;
            std::size_t consumed = 0;
            try {
                consumed = queue.consume_batch(3, [&](ThrowOn& element) {
                    if (element.value == throw_value) {
                        element.value += 100;
                        throw std::runtime_error("callback");
                    }
                });
            } catch (const std::runtime_error&) {
                threw = true;
            }
            std::ostringstream line;
            line << "consume throw_value=" << throw_value
                 << " threw=" << threw << " consumed=" << consumed;
            failure.history.push_back(line.str());
            if (!threw) {
                for (std::size_t i = 0; i < consumed; ++i) {
                    check(!model.empty(), failure, "consume overshot model");
                    model.pop_front();
                }
            } else {
                check(!model.empty(), failure, "callback threw on empty model");
                check(model.front() == throw_value, failure,
                    "callback threw on unexpected front");
                // Prefix before the throwing element was consumed. The throwing
                // element remains, possibly modified.
                ThrowOn* live = queue.front();
                check(live != nullptr, failure, "throwing element disappeared");
                check(live->value == throw_value + 100, failure,
                    "throwing element modification was lost");
                model.front() = live->value;
            }
        } else {
            ThrowOn* live = queue.front();
            if (model.empty()) {
                check(live == nullptr, failure, "front nonempty");
            } else {
                check(live != nullptr, failure, "front empty");
                check(live->value == model.front(), failure, "front mismatch");
                queue.pop();
                model.pop_front();
            }
        }

        if (model.empty()) {
            check(queue.front() == nullptr, failure, "model empty queue not empty");
        } else {
            ThrowOn* live = queue.front();
            check(live != nullptr, failure, "model nonempty queue empty");
            check(live->value == model.front(), failure, "exception model front mismatch");
        }
    }
}

template<typename Index, typename Layout, typename Order, typename Batch>
void run_capacity_set(std::uint64_t seed) {
    run_int_model<staticflow::spsc_queue<int,
        staticflow::capacity<2>, Index, Layout, Order, Batch>>(seed, 400);
    run_int_model<staticflow::spsc_queue<int,
        staticflow::capacity<3>, Index, Layout, Order, Batch>>(seed + 1, 400);
    run_int_model<staticflow::spsc_queue<int,
        staticflow::capacity<5>, Index, Layout, Order, Batch>>(seed + 2, 800);
    run_int_model<staticflow::spsc_queue<int,
        staticflow::capacity<8>, Index, Layout, Order, Batch>>(seed + 3, 800);
}

template<typename Layout, typename Order, typename Batch>
void run_index_set(std::uint64_t seed) {
    run_capacity_set<staticflow::uncached_index, Layout, Order, Batch>(seed);
    run_capacity_set<staticflow::cached_index, Layout, Order, Batch>(seed + 10);
}

template<typename Order, typename Batch>
void run_layout_set(std::uint64_t seed) {
    run_index_set<staticflow::unpadded, Order, Batch>(seed);
    run_index_set<staticflow::padded, Order, Batch>(seed + 20);
}

template<typename Batch>
void run_order_set(std::uint64_t seed) {
    run_layout_set<staticflow::acquire_release, Batch>(seed);
    run_layout_set<staticflow::sequential_consistency, Batch>(seed + 40);
}

}  // namespace

int main() {
    constexpr std::uint64_t seed = 0xC0FFEEULL;
    run_order_set<staticflow::batch<4>>(seed);
    run_order_set<staticflow::batch<32>>(seed + 100);
    run_lifetime(seed + 200, 2000);
    run_exceptions(seed + 300, 800);
    std::cout << "all randomized differential tests passed\n";
    return 0;
}
