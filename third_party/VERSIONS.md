# External baseline versions

These libraries are vendored or installed for benchmarks only. They are not
part of the StaticFlow core headers.

| Library | Version / commit | License | Configuration used |
|---|---|---|---|
| Rigtorp SPSCQueue | v2.0.1, `cd49c7cb430fbb298d981c1793c0d46348c4c9d5` | MIT | `rigtorp::SPSCQueue<T>(usable_capacity)`; `try_push` / `try_pop`; in-place `front` / `pop` |
| Boost.Lockfree `spsc_queue` | Boost 1.92.0 (`BOOST_LIB_VERSION` 1_92), Homebrew `boost 1.92.0_1` | Boost Software License 1.0 | `boost::lockfree::spsc_queue<T, capacity<Usable>>`; `push` / `pop` |
| Moodycamel ReaderWriterQueue | v1.0.7, `8b2176698e9bdaba653cdc20c32b54737a934b47` | Simplified BSD | `ReaderWriterQueue<T>(usable_capacity)`; non-allocating `try_enqueue` / `try_dequeue` |
| Folly `ProducerConsumerQueue` | v2026.12.14.00, `0127718847eda61a25b73dcc8536a3aef26d8002` | Apache License 2.0 | `ProducerConsumerQueue<T>(usable_capacity)`; `write` / `read`; in-place `frontPtr` / `popFront`. Header-only build with a local `folly-config.h` stub |
| AtomicQueue | v1.9.5, `30917a2a09093b43ab56ecdcacf57ad99e3511e7` | MIT | `AtomicQueue2<T, Usable, true, true, false, true>` SPSC mode; `try_push` / `try_pop`. Usable capacities 64, 1024, and 65536 are powers of two |
| Drogalis SPSCQueue | `63ff66a50b4f3e42bf5196b0674cd97f68490ea8` | MIT | heap `dro::SPSCQueue<T>(usable_capacity)`; `try_push` / `try_pop`. Requires default-constructible, assignable `T` |
| DPDK `rte_ring` | not integrated | BSD-3-Clause | Optional Linux baseline. This evaluation ran on macOS, where DPDK `rte_ring` is unavailable |

Usable capacity is the maximum number of elements the queue can hold at once.
StaticFlow `capacity<N>` is the storage size, so usable capacity is `N - 1`.
Rigtorp, Boost, Folly, Drogalis, and StaticFlow all reserve or otherwise
account for the empty/full distinction internally. Moodycamel `try_enqueue`
does not allocate after the constructor preallocation used here.

DPDK was omitted because the measured machine is macOS 15.4 on Apple M1, not
because of relative performance.
