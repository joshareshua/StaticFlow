# Correctness notes: progress, counters, and object states

This note corrects the Stage 9 progress analysis. It applies to the live
`staticflow::spsc_queue` and to the preserved experimental baselines.

## Conceptual counters and numerical indices

The correctness argument uses conceptual producer and consumer counters `P`
and `C`. Those counters are monotonically increasing and unbounded in the
model. A successful publication increments `P`. A successful reclamation
increments `C`.

The implementation stores wrapping numerical indices:

```text
numerical_index = conceptual_counter % storage
```

`storage` is `N` and usable capacity is `N - 1`. Empty is `P == C`. Full is
`P - C == N - 1`. After wraparound, the numerical producer index can be
smaller than the numerical consumer index. Availability therefore uses
modular arithmetic on the numerical indices, while the invariants themselves
are stated on the conceptual counters.

A cached remote index is a previous observation of a wrapping numerical
index. It remains conservative only because the reserved slot keeps
`P - C <= N - 1`, so a stale cache cannot skip a full wrap and alias to a
false free slot or a false live element.

## Object states during a batch

These four states are distinct:

- **Live.** The slot contains a constructed `T` whose lifetime has begun and
  whose destructor has not started.
- **Published.** The producer has stored a tail that makes the live object
  visible to the consumer. A constructed object is unpublished until that
  store.
- **Consumed.** The consumer has finished the logical receive, either by
  `try_pop` assignment, by `front`/`pop`, or by a successful `consume_batch`
  callback followed by destruction.
- **Reclaimed.** The consumer has stored a head that allows the producer to
  reuse the slot.

During `try_push_batch`, a constructed prefix can be live and unpublished.
The final tail store publishes that prefix. If construction throws after `k`
successful constructions, those `k` objects are published and remain live
until the consumer receives them.

During `consume_batch`, a successful callback is followed by destruction.
Those objects are consumed and no longer live, but they stay unreclaimed
until the final head store. If the callback throws, the consumed prefix is
destroyed and published, and the throwing element remains live.

## Progress guarantees

The C++ standard distinguishes lock-free and lock-based execution
([intro.progress]). Lock-free means that some thread makes progress in a
finite number of steps. Wait-free means that every operation completes in a
finite number of steps. Obstruction-free means that an operation completes
if it runs in isolation for long enough.

`std::atomic<std::size_t>` being lock-free does not automatically make those
atomic operations wait-free. Lock-freedom is a progress guarantee for the
atomic type. Wait-freedom of a particular load or store is an implementation
property. On the machine used for Stage 10,
`std::atomic<std::size_t>::is_always_lock_free` is true. That fact is not a
language guarantee of wait-free atomics.

Non-throwing destruction does not imply wait-free destruction. `pop()` and
`consume_batch` require `T` to be nothrow-destructible so that reclamation
cannot fail by exception. A destructor can still loop, block, or take
unbounded time.

Queue control flow for `try_push`, `try_emplace`, `try_pop`, `front`, and
`pop` uses a bounded number of atomic loads and stores. That control flow is
wait-free only when the accompanying user operations are wait-free:

- `try_push` / `try_emplace`: construction of `T`
- `try_pop`: assignment into the output object, then destruction
- `front`: no user code
- `pop`: destruction of `T`

Batch progress also depends on iterator operations, callbacks, and element
operations:

- `try_push_batch` compares and increments iterators, reads `*first`,
  constructs each accepted element, and finally stores the tail. The loop is
  bounded by `max_count`, the observed free slots, and the iterator range.
  The operation is wait-free only when those iterator operations and
  constructions are wait-free and `max_count` is finite.
- `consume_batch` invokes the callback, destroys each consumed element, and
  finally stores the head. The loop is bounded by `max_count` and the
  observed occupancy. The operation is wait-free only when the callback and
  destructor are wait-free and `max_count` is finite.

A full `try_push` returns `false`. An empty `try_pop` or `front` returns
failure. Those results are observations, not waits for the other thread.

These claims do not extend to arbitrary user-defined types. A constructor,
assignment operator, destructor, iterator, or callback can block or run
without bound.
