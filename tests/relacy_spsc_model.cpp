#include "relacy/relacy_std.hpp"

#include <cstddef>
#include <iostream>

namespace {

constexpr std::size_t storage = 4;

template<bool Cached, bool PublishRelease, bool ReclaimRelease>
struct ReducedQueue {
    rl::atomic<std::size_t> head;
    rl::atomic<std::size_t> tail;
    std::size_t cached_head = 0;
    std::size_t cached_tail = 0;
    rl::var<int> slots[storage];

    void init() {
        head.store(0, rl::memory_order_relaxed);
        tail.store(0, rl::memory_order_relaxed);
        cached_head = 0;
        cached_tail = 0;
        for (std::size_t i = 0; i < storage; ++i) {
            slots[i]($) = 0;
        }
    }

    bool try_push(int value) {
        const std::size_t t = tail.load(rl::memory_order_relaxed);
        const std::size_t next = (t + 1) % storage;
        if constexpr (Cached) {
            if (next == cached_head) {
                cached_head = head.load(ReclaimRelease
                    ? rl::memory_order_acquire
                    : rl::memory_order_relaxed);
                if (next == cached_head) {
                    return false;
                }
            }
        } else if (next == head.load(ReclaimRelease
                ? rl::memory_order_acquire
                : rl::memory_order_relaxed)) {
            return false;
        }
        slots[t]($) = value;
        tail.store(next, PublishRelease
            ? rl::memory_order_release
            : rl::memory_order_relaxed);
        return true;
    }

    bool try_pop(int& value) {
        const std::size_t h = head.load(rl::memory_order_relaxed);
        if constexpr (Cached) {
            if (h == cached_tail) {
                cached_tail = tail.load(PublishRelease
                    ? rl::memory_order_acquire
                    : rl::memory_order_relaxed);
                if (h == cached_tail) {
                    return false;
                }
            }
        } else if (h == tail.load(PublishRelease
                ? rl::memory_order_acquire
                : rl::memory_order_relaxed)) {
            return false;
        }
        value = slots[h]($);
        head.store((h + 1) % storage, ReclaimRelease
            ? rl::memory_order_release
            : rl::memory_order_relaxed);
        return true;
    }

    std::size_t try_push_batch(const int* values, std::size_t count) {
        const std::size_t t = tail.load(rl::memory_order_relaxed);
        std::size_t available = 0;
        if constexpr (Cached) {
            available = (cached_head + storage - t - 1) % storage;
            if (available < count) {
                cached_head = head.load(ReclaimRelease
                    ? rl::memory_order_acquire
                    : rl::memory_order_relaxed);
                available = (cached_head + storage - t - 1) % storage;
            }
        } else {
            const std::size_t h = head.load(ReclaimRelease
                ? rl::memory_order_acquire
                : rl::memory_order_relaxed);
            available = (h + storage - t - 1) % storage;
        }
        const std::size_t n = count < available ? count : available;
        for (std::size_t i = 0; i < n; ++i) {
            slots[(t + i) % storage]($) = values[i];
        }
        if (n != 0) {
            tail.store((t + n) % storage, PublishRelease
                ? rl::memory_order_release
                : rl::memory_order_relaxed);
        }
        return n;
    }

    std::size_t consume_batch(int* out, std::size_t count) {
        const std::size_t h = head.load(rl::memory_order_relaxed);
        std::size_t available = 0;
        if constexpr (Cached) {
            available = (cached_tail + storage - h) % storage;
            if (available < count) {
                cached_tail = tail.load(PublishRelease
                    ? rl::memory_order_acquire
                    : rl::memory_order_relaxed);
                available = (cached_tail + storage - h) % storage;
            }
        } else {
            const std::size_t t = tail.load(PublishRelease
                ? rl::memory_order_acquire
                : rl::memory_order_relaxed);
            available = (t + storage - h) % storage;
        }
        const std::size_t n = count < available ? count : available;
        for (std::size_t i = 0; i < n; ++i) {
            out[i] = slots[(h + i) % storage]($);
        }
        if (n != 0) {
            head.store((h + n) % storage, ReclaimRelease
                ? rl::memory_order_release
                : rl::memory_order_relaxed);
        }
        return n;
    }
};

template<bool Cached, bool PublishRelease, bool ReclaimRelease>
struct SingleTransfer : rl::test_suite<SingleTransfer<Cached, PublishRelease, ReclaimRelease>, 2> {
    ReducedQueue<Cached, PublishRelease, ReclaimRelease> queue;
    int seen[2] = {};
    int seen_count = 0;

    void before() {
        queue.init();
        seen[0] = 0;
        seen[1] = 0;
        seen_count = 0;
    }

    void thread(unsigned index) {
        if (index == 0) {
            RL_ASSERT(queue.try_push(11));
            RL_ASSERT(queue.try_push(22));
        } else {
            int value = 0;
            if (queue.try_pop(value)) {
                seen[seen_count++] = value;
            }
            if (queue.try_pop(value)) {
                seen[seen_count++] = value;
            }
        }
    }

    void after() {
        int expected[2] = {11, 22};
        int index = 0;
        for (int i = 0; i < seen_count; ++i) {
            RL_ASSERT(seen[i] == expected[index]);
            ++index;
        }
        int value = 0;
        while (queue.try_pop(value)) {
            RL_ASSERT(index < 2);
            RL_ASSERT(value == expected[index]);
            ++index;
        }
        RL_ASSERT(index == 2);
    }
};

template<bool Cached>
struct SpscWrap : rl::test_suite<SpscWrap<Cached>, 2> {
    ReducedQueue<Cached, true, true> queue;
    int seen[4] = {};
    int seen_count = 0;
    bool pushed_fourth = false;

    void before() {
        queue.init();
        seen_count = 0;
        pushed_fourth = false;
    }

    void thread(unsigned index) {
        if (index == 0) {
            RL_ASSERT(queue.try_push(1));
            RL_ASSERT(queue.try_push(2));
            RL_ASSERT(queue.try_push(3));
            pushed_fourth = queue.try_push(4);
        } else {
            for (int attempt = 0; attempt < 4; ++attempt) {
                int value = 0;
                if (queue.try_pop(value)) {
                    seen[seen_count++] = value;
                }
            }
        }
    }

    void after() {
        int expected = 1;
        for (int i = 0; i < seen_count; ++i) {
            RL_ASSERT(seen[i] == expected);
            ++expected;
        }
        int value = 0;
        while (queue.try_pop(value)) {
            RL_ASSERT(value == expected);
            ++expected;
        }
        RL_ASSERT(expected == (pushed_fourth ? 5 : 4));
    }
};

template<bool Cached>
struct BatchPublish : rl::test_suite<BatchPublish<Cached>, 2> {
    ReducedQueue<Cached, true, true> queue;
    int seen[3] = {};
    int seen_count = 0;

    void before() {
        queue.init();
        seen_count = 0;
    }

    void thread(unsigned index) {
        if (index == 0) {
            const int values[3] = {7, 8, 9};
            RL_ASSERT(queue.try_push_batch(values, 3) == 3);
        } else {
            int out[3] = {};
            const std::size_t got = queue.consume_batch(out, 3);
            for (std::size_t i = 0; i < got; ++i) {
                seen[seen_count++] = out[i];
            }
        }
    }

    void after() {
        int expected[3] = {7, 8, 9};
        int index = 0;
        for (int i = 0; i < seen_count; ++i) {
            RL_ASSERT(seen[i] == expected[index]);
            ++index;
        }
        int out[3] = {};
        const std::size_t got = queue.consume_batch(out, 3);
        for (std::size_t i = 0; i < got; ++i) {
            RL_ASSERT(index < 3);
            RL_ASSERT(out[i] == expected[index]);
            ++index;
        }
        RL_ASSERT(index == 3);
    }
};

template<bool ReclaimRelease>
struct ReclaimReuse : rl::test_suite<ReclaimReuse<ReclaimRelease>, 2> {
    ReducedQueue<false, true, ReclaimRelease> queue;
    int seen[4] = {};
    int seen_count = 0;
    bool reused = false;

    void before() {
        queue.init();
        seen_count = 0;
        reused = false;
    }

    void thread(unsigned index) {
        if (index == 0) {
            RL_ASSERT(queue.try_push(1));
            RL_ASSERT(queue.try_push(2));
            RL_ASSERT(queue.try_push(3));
            reused = queue.try_push(4);
        } else {
            for (int attempt = 0; attempt < 4; ++attempt) {
                int value = 0;
                if (queue.try_pop(value)) {
                    seen[seen_count++] = value;
                }
            }
        }
    }

    void after() {
        int expected = 1;
        for (int i = 0; i < seen_count; ++i) {
            RL_ASSERT(seen[i] == expected);
            ++expected;
        }
        int value = 0;
        while (queue.try_pop(value)) {
            RL_ASSERT(value == expected);
            ++expected;
        }
        RL_ASSERT(expected == (reused ? 5 : 4));
    }
};

template<bool ReleaseReclaim, bool AcquireObserve>
struct ReclaimLitmus : rl::test_suite<ReclaimLitmus<ReleaseReclaim, AcquireObserve>, 2> {
    rl::var<int> slot;
    rl::atomic<int> head;

    void before() {
        slot($) = 1;
        head.store(0, rl::memory_order_relaxed);
    }

    void thread(unsigned index) {
        if (index == 0) {
            RL_ASSERT(slot($) == 1);
            head.store(1, ReleaseReclaim
                ? rl::memory_order_release
                : rl::memory_order_relaxed);
        } else if (head.load(AcquireObserve
                ? rl::memory_order_acquire
                : rl::memory_order_relaxed) == 1) {
            slot($) = 2;
        }
    }
};

struct MessagePassingWeak : rl::test_suite<MessagePassingWeak, 2> {
    rl::var<int> data;
    rl::atomic<int> flag;

    void before() {
        data($) = 0;
        flag.store(0, rl::memory_order_relaxed);
    }

    void thread(unsigned index) {
        if (index == 0) {
            data($) = 1;
            flag.store(1, rl::memory_order_relaxed);
        } else if (flag.load(rl::memory_order_relaxed) == 1) {
            RL_ASSERT(data($) == 1);
        }
    }
};

template<typename Test>
bool full_search() {
    rl::test_params params;
    params.search_type = rl::sched_full;
    params.output_stream = &std::cout;
    params.progress_stream = &std::cout;
    params.progress_output_period = 0;
    const bool ok = rl::simulate<Test>(params);
    std::cout << "relacy full search " << (ok ? "passed" : "failed") << "\n";
    return ok;
}

template<typename Test>
bool random_search(unsigned iterations) {
    rl::test_params params;
    params.search_type = rl::sched_random;
    params.iteration_count = iterations;
    params.output_stream = &std::cout;
    params.progress_stream = &std::cout;
    params.progress_output_period = 0;
    const bool ok = rl::simulate<Test>(params);
    std::cout << "relacy random search " << iterations << " "
              << (ok ? "passed" : "failed") << "\n";
    return ok;
}

}  // namespace

int main() {
    bool ok = true;
    ok = full_search<SingleTransfer<false, true, true>>() && ok;
    ok = full_search<SingleTransfer<true, true, true>>() && ok;
    ok = random_search<SpscWrap<false>>(100000) && ok;
    ok = random_search<SpscWrap<true>>(100000) && ok;
    ok = random_search<BatchPublish<false>>(100000) && ok;
    ok = random_search<BatchPublish<true>>(100000) && ok;
    ok = random_search<ReclaimReuse<true>>(100000) && ok;
    ok = full_search<ReclaimLitmus<true, true>>() && ok;

    const bool weak_publish = full_search<SingleTransfer<false, false, true>>();
    const bool weak_reclaim = full_search<ReclaimLitmus<false, true>>();
    const bool weak_mp = full_search<MessagePassingWeak>();

    std::cout << "negative relaxed publication detected=" << (!weak_publish) << "\n";
    std::cout << "negative relaxed reclamation detected=" << (!weak_reclaim) << "\n";
    std::cout << "negative relaxed message-passing detected=" << (!weak_mp) << "\n";

    if (!ok) {
        std::cerr << "correct reduced models failed Relacy search\n";
        return 1;
    }
    if (weak_publish || weak_reclaim || weak_mp) {
        std::cerr << "negative control was not detected\n";
        return 1;
    }

    std::cout << "Relacy verified bounded reduced models only\n";
    std::cout << "all Relacy model checks passed\n";
    return 0;
}
