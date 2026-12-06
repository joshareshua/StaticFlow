#include "staticflow/ring_buffer.hpp"

#include <cassert>
#include <iostream>
#include <string>

#ifdef NDEBUG
#error "ring_buffer tests require assertions; configure a build without NDEBUG"
#endif

static_assert(staticflow::ring_buffer<int, 2>{}.capacity() == 1);
static_assert(staticflow::ring_buffer<int, 4>{}.capacity() == 3);
static_assert(staticflow::ring_buffer<int, 5>{}.capacity() == 4);

void test_initial_empty_and_usable_capacity() {
    staticflow::ring_buffer<int, 4> buffer;

    assert(buffer.empty());
    assert(!buffer.full());
    assert(buffer.capacity() == 3);

    int observed = 42;
    const bool popped = buffer.try_pop(observed);
    assert(!popped);
    assert(observed == 42);
}

void test_push_pop_and_fifo() {
    staticflow::ring_buffer<int, 4> buffer;

    assert(buffer.try_push(10));
    assert(!buffer.empty());
    assert(buffer.try_push(20));
    assert(buffer.try_push(30));

    int value = 0;
    assert(buffer.try_pop(value));
    assert(value == 10);
    assert(buffer.try_pop(value));
    assert(value == 20);
    assert(buffer.try_pop(value));
    assert(value == 30);
    assert(buffer.empty());
}

void test_full_buffer_rejects_push_without_losing_elements() {
    staticflow::ring_buffer<int, 4> buffer;

    assert(buffer.try_push(1));
    assert(buffer.try_push(2));
    assert(buffer.try_push(3));
    assert(buffer.full());
    assert(buffer.capacity() == 3);

    const bool pushed = buffer.try_push(4);
    assert(!pushed);
    assert(buffer.full());

    int value = 0;
    assert(buffer.try_pop(value));
    assert(value == 1);
    assert(buffer.try_pop(value));
    assert(value == 2);
    assert(buffer.try_pop(value));
    assert(value == 3);
    assert(buffer.empty());

    const bool popped = buffer.try_pop(value);
    assert(!popped);
    assert(value == 3);
}

void test_wraparound() {
    staticflow::ring_buffer<int, 4> buffer;

    assert(buffer.try_push(1));
    assert(buffer.try_push(2));
    assert(buffer.try_push(3));
    assert(buffer.full());

    int value = 0;
    assert(buffer.try_pop(value));
    assert(value == 1);

    // tail_ was at the last slot. This insertion wraps it to index 0.
    assert(buffer.try_push(4));
    assert(buffer.full());

    assert(buffer.try_pop(value));
    assert(value == 2);
    assert(buffer.try_pop(value));
    assert(value == 3);
    assert(buffer.try_pop(value));
    assert(value == 4);
    assert(buffer.empty());
    assert(!buffer.full());
}

void test_repeated_wraparound() {
    staticflow::ring_buffer<int, 4> buffer;
    int next_in = 0;
    int next_out = 0;

    for (int cycle = 0; cycle < 40; ++cycle) {
        while (!buffer.full()) {
            const bool pushed = buffer.try_push(next_in);
            assert(pushed);
            ++next_in;
        }

        const bool rejected = buffer.try_push(-1);
        assert(!rejected);

        for (int n = 0; n < 2; ++n) {
            int value = -1;
            const bool popped = buffer.try_pop(value);
            assert(popped);
            assert(value == next_out);
            ++next_out;
        }
    }

    while (!buffer.empty()) {
        int value = -1;
        const bool popped = buffer.try_pop(value);
        assert(popped);
        assert(value == next_out);
        ++next_out;
    }

    assert(buffer.empty());
    assert(next_in == next_out);
    assert(static_cast<std::size_t>(next_in) > buffer.capacity());
}

void test_minimum_storage_size() {
    staticflow::ring_buffer<int, 2> buffer;

    assert(buffer.capacity() == 1);
    assert(buffer.empty());
    assert(!buffer.full());

    assert(buffer.try_push(7));
    assert(buffer.full());
    assert(!buffer.empty());
    assert(!buffer.try_push(8));

    int value = 0;
    assert(buffer.try_pop(value));
    assert(value == 7);
    assert(buffer.empty());
    assert(!buffer.full());

    // The only usable slot now sits at the opposite index from construction.
    assert(buffer.try_push(9));
    assert(buffer.full());
    assert(buffer.try_pop(value));
    assert(value == 9);
    assert(buffer.empty());

    for (int i = 0; i < 10; ++i) {
        assert(buffer.try_push(i));
        assert(!buffer.try_push(i + 100));
        assert(buffer.try_pop(value));
        assert(value == i);
        assert(buffer.empty());
    }
}

void test_non_power_of_two_storage() {
    staticflow::ring_buffer<int, 5> buffer;
    assert(buffer.capacity() == 4);

    int next_in = 100;
    int next_out = 100;

    for (int cycle = 0; cycle < 25; ++cycle) {
        std::size_t pushed_count = 0;
        while (!buffer.full()) {
            const bool pushed = buffer.try_push(next_in);
            assert(pushed);
            ++next_in;
            ++pushed_count;
        }
        assert(pushed_count <= buffer.capacity());
        assert(!buffer.try_push(-1));

        int value = 0;
        const bool popped = buffer.try_pop(value);
        assert(popped);
        assert(value == next_out);
        ++next_out;
    }

    while (!buffer.empty()) {
        int value = 0;
        const bool popped = buffer.try_pop(value);
        assert(popped);
        assert(value == next_out);
        ++next_out;
    }

    assert(next_in == next_out);
}

void test_string_elements() {
    staticflow::ring_buffer<std::string, 3> buffer;
    assert(buffer.capacity() == 2);

    const std::string alpha(64, 'a');
    const std::string beta(64, 'b');
    const std::string gamma(64, 'c');

    assert(buffer.try_push(alpha));
    assert(buffer.try_push(beta));
    assert(buffer.full());
    assert(!buffer.try_push(gamma));

    std::string value = "unchanged";
    assert(buffer.try_pop(value));
    assert(value == alpha);

    assert(buffer.try_push(gamma));
    assert(buffer.full());

    assert(buffer.try_pop(value));
    assert(value == beta);
    assert(buffer.try_pop(value));
    assert(value == gamma);
    assert(buffer.empty());

    const bool popped = buffer.try_pop(value);
    assert(!popped);
    assert(value == gamma);
}

int main() {
    test_initial_empty_and_usable_capacity();
    test_push_pop_and_fifo();
    test_full_buffer_rejects_push_without_losing_elements();
    test_wraparound();
    test_repeated_wraparound();
    test_minimum_storage_size();
    test_non_power_of_two_storage();
    test_string_elements();

    std::cout << "all ring_buffer tests passed\n";
    return 0;
}
