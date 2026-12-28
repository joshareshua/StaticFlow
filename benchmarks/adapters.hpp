#pragma once

#include <cstddef>
#include <cstdint>
#include <utility>

#include <atomic_queue/atomic_queue.h>
#include <boost/lockfree/spsc_queue.hpp>
#include <dro/spsc-queue.hpp>
#include <folly/ProducerConsumerQueue.h>
#include <readerwriterqueue.h>
#include <rigtorp/SPSCQueue.h>

#include <staticflow/mutex_queue.hpp>
#include <staticflow/spsc_queue.hpp>
#include <staticflow/spsc_queue_acq_rel.hpp>
#include <staticflow/spsc_queue_cached.hpp>
#include <staticflow/spsc_queue_padded.hpp>
#include <staticflow/spsc_queue_seq_cst.hpp>
#include <staticflow/spsc_queue_stage6.hpp>
#include <staticflow/spsc_queue_stage7.hpp>
#include <staticflow/spsc_queue_stage8.hpp>
#include <staticflow/tuned_config.hpp>

namespace staticflow::bench {

template<typename T, std::size_t Storage>
struct mutex_adapter {
    mutex_queue<T, Storage> queue;
    static constexpr bool has_inplace = false;
    static constexpr bool has_batch = false;
    explicit mutex_adapter(std::size_t) {}
    bool try_push(const T& value) { return queue.try_push(value); }
    bool try_pop(T& value) { return queue.try_pop(value); }
    std::size_t capacity() const { return queue.capacity(); }
    std::size_t footprint() const { return sizeof(queue); }
};

template<typename T, std::size_t Storage>
struct seq_cst_adapter {
    spsc_queue_seq_cst<T, Storage> queue;
    static constexpr bool has_inplace = false;
    static constexpr bool has_batch = false;
    explicit seq_cst_adapter(std::size_t) {}
    bool try_push(const T& value) { return queue.try_push(value); }
    bool try_pop(T& value) { return queue.try_pop(value); }
    std::size_t capacity() const { return queue.capacity(); }
    std::size_t footprint() const { return sizeof(queue); }
};

template<typename T, std::size_t Storage>
struct acq_rel_adapter {
    spsc_queue_acq_rel<T, Storage> queue;
    static constexpr bool has_inplace = false;
    static constexpr bool has_batch = false;
    explicit acq_rel_adapter(std::size_t) {}
    bool try_push(const T& value) { return queue.try_push(value); }
    bool try_pop(T& value) { return queue.try_pop(value); }
    std::size_t capacity() const { return queue.capacity(); }
    std::size_t footprint() const { return sizeof(queue); }
};

template<typename T, std::size_t Storage>
struct padded_adapter {
    spsc_queue_padded<T, Storage> queue;
    static constexpr bool has_inplace = false;
    static constexpr bool has_batch = false;
    explicit padded_adapter(std::size_t) {}
    bool try_push(const T& value) { return queue.try_push(value); }
    bool try_pop(T& value) { return queue.try_pop(value); }
    std::size_t capacity() const { return queue.capacity(); }
    std::size_t footprint() const { return sizeof(queue); }
};

template<typename T, std::size_t Storage>
struct cached_adapter {
    spsc_queue_cached<T, Storage> queue;
    static constexpr bool has_inplace = false;
    static constexpr bool has_batch = false;
    explicit cached_adapter(std::size_t) {}
    bool try_push(const T& value) { return queue.try_push(value); }
    bool try_pop(T& value) { return queue.try_pop(value); }
    std::size_t capacity() const { return queue.capacity(); }
    std::size_t footprint() const { return sizeof(queue); }
};

template<typename Queue, typename T>
struct stage6_adapter {
    Queue queue;
    static constexpr bool has_inplace = false;
    static constexpr bool has_batch = false;
    explicit stage6_adapter(std::size_t) {}
    bool try_push(const T& value) { return queue.try_push(value); }
    bool try_pop(T& value) { return queue.try_pop(value); }
    std::size_t capacity() const { return queue.capacity(); }
    std::size_t footprint() const { return sizeof(queue); }
};

template<typename Queue, typename T>
struct inplace_adapter {
    Queue queue;
    static constexpr bool has_inplace = true;
    static constexpr bool has_batch = false;
    explicit inplace_adapter(std::size_t) {}
    bool try_push(const T& value) { return queue.try_push(value); }
    bool try_pop(T& value) { return queue.try_pop(value); }
    T* front() { return queue.front(); }
    void pop() { queue.pop(); }
    std::size_t capacity() const { return queue.capacity(); }
    std::size_t footprint() const { return sizeof(queue); }
};

template<typename Queue, typename T>
struct batch_adapter {
    Queue queue;
    static constexpr bool has_inplace = true;
    static constexpr bool has_batch = true;
    explicit batch_adapter(std::size_t) {}
    bool try_push(const T& value) { return queue.try_push(value); }
    bool try_pop(T& value) { return queue.try_pop(value); }
    T* front() { return queue.front(); }
    void pop() { queue.pop(); }
    template<typename It>
    std::size_t try_push_batch(It first, It last, std::size_t max_count) {
        return queue.try_push_batch(first, last, max_count);
    }
    template<typename F>
    std::size_t consume_batch(std::size_t max_count, F&& callback) {
        return queue.consume_batch(max_count, std::forward<F>(callback));
    }
    std::size_t capacity() const { return queue.capacity(); }
    std::size_t footprint() const { return sizeof(queue); }
};

template<typename T>
struct rigtorp_adapter {
    rigtorp::SPSCQueue<T> queue;
    static constexpr bool has_inplace = true;
    static constexpr bool has_batch = false;
    explicit rigtorp_adapter(std::size_t usable) : queue(usable) {}
    bool try_push(const T& value) { return queue.try_push(value); }
    bool try_pop(T& value) { return queue.try_pop(value); }
    T* front() { return queue.front(); }
    void pop() { queue.pop(); }
    std::size_t capacity() const { return queue.capacity(); }
    std::size_t footprint() const {
        return sizeof(queue) + (queue.capacity() + 1) * sizeof(T);
    }
};

template<typename T, std::size_t Usable>
struct boost_adapter {
    boost::lockfree::spsc_queue<T, boost::lockfree::capacity<Usable>> queue;
    static constexpr bool has_inplace = false;
    static constexpr bool has_batch = false;
    explicit boost_adapter(std::size_t) {}
    bool try_push(const T& value) { return queue.push(value); }
    bool try_pop(T& value) { return queue.pop(value); }
    std::size_t capacity() const { return Usable; }
    std::size_t footprint() const { return sizeof(queue); }
};

template<typename T>
struct moodycamel_adapter {
    moodycamel::ReaderWriterQueue<T> queue;
    std::size_t usable_;
    static constexpr bool has_inplace = false;
    static constexpr bool has_batch = false;
    explicit moodycamel_adapter(std::size_t usable) : queue(usable), usable_(usable) {}
    bool try_push(const T& value) { return queue.try_enqueue(value); }
    bool try_pop(T& value) { return queue.try_dequeue(value); }
    std::size_t capacity() const { return usable_; }
    std::size_t footprint() const { return sizeof(queue); }
};

template<typename T>
struct folly_adapter {
    folly::ProducerConsumerQueue<T> queue;
    static constexpr bool has_inplace = true;
    static constexpr bool has_batch = false;
    explicit folly_adapter(std::size_t usable)
        : queue(static_cast<std::uint32_t>(usable)) {}
    bool try_push(const T& value) { return queue.write(value); }
    bool try_pop(T& value) { return queue.read(value); }
    T* front() { return queue.frontPtr(); }
    void pop() { queue.popFront(); }
    std::size_t capacity() const { return queue.capacity(); }
    std::size_t footprint() const {
        return sizeof(queue) + queue.capacity() * sizeof(T);
    }
};

template<typename T, unsigned Usable>
struct atomic_adapter {
    atomic_queue::AtomicQueue2<T, Usable, true, true, false, true> queue;
    static constexpr bool has_inplace = false;
    static constexpr bool has_batch = false;
    explicit atomic_adapter(std::size_t) {}
    bool try_push(const T& value) { return queue.try_push(T(value)); }
    bool try_pop(T& value) { return queue.try_pop(value); }
    std::size_t capacity() const { return Usable; }
    std::size_t footprint() const { return sizeof(queue); }
};

template<typename T>
struct drogalis_adapter {
    dro::SPSCQueue<T> queue;
    static constexpr bool has_inplace = false;
    static constexpr bool has_batch = false;
    explicit drogalis_adapter(std::size_t usable) : queue(usable) {}
    bool try_push(const T& value) { return queue.try_push(value); }
    bool try_pop(T& value) { return queue.try_pop(value); }
    std::size_t capacity() const { return queue.capacity(); }
    std::size_t footprint() const {
        return sizeof(queue) + (queue.capacity() + 1) * sizeof(T);
    }
};

}  // namespace staticflow::bench
