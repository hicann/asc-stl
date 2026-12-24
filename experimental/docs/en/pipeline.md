# `<asc/pipeline>` — SIMT pipelines and GM-to-UB copies

For C++17 or C++20, put `experimental/include` before `include` on the include path and include `<asc/pipeline>`. Pipeline creation, copies and stage operations target pure SIMT kernels on Ascend 950PR and 950DT. Calls from host code, a mixed-mode SIMT VF or an AIV control section fail to compile.

## Choosing a scope

`pipeline<Scope>` selects an implementation at compile time. Start by identifying which threads write the data each thread reads.

| Use case | Factory and scope | Reading and reuse |
| --- | --- | --- |
| Each thread reads only its own copies | `asc::make_pipeline()` selects `thread_scope_thread` | Operations are ordered within the calling thread. It can reuse its storage once it finishes reading. |
| Threads read each other's copies within a block | `asc::make_pipeline(group, state)` selects `thread_scope_block` | Wait for all threads to commit a batch before reading it and for all readers to release a slot before overwriting it. |

Launch each kernel below with one block of 64 threads. The input contains integers 1 through 192 in three batches of 64. Each thread `t` pairs with thread `t ^ 32` in the other warp. Both output the sum of the pair, so threads 0 and 32 each produce `1 + 33 = 34` in the first batch. Use separate outputs and include `<asc/std/new>`, `<simt_api/cooperative_groups.h>` and `<simt_api/device_sync_functions.h>` as well.

### Each thread copies both inputs

Thread 0 copies `x[0]` and `x[32]` and reads `a[0]` and `b[0]` without waiting for thread 32. Thread 32 copies the same two values. The block copies 128 integers per batch.

```cpp
__global__ void pair_sum_thread(const int* x, int* y)
{
    __ubuf__ int a[64], b[64];
    unsigned t = threadIdx.x;
    unsigned peer = t ^ 32;
    auto p = asc::make_pipeline();

    for (unsigned base = 0; base < 192; base += 64) {
        p.producer_acquire();
        asc::memcpy_async(a + t, x + base + t, sizeof(int), p);
        asc::memcpy_async(b + t, x + base + peer, sizeof(int), p);
        p.producer_commit();

        p.consumer_wait();
        y[base + t] = a[t] + b[t];
        p.consumer_release();
    }
}
```

The thread specialization has no shared counters. Copies complete before returning, so `producer_acquire()` and `consumer_release()` return immediately. `producer_commit()` and `consumer_wait()` issue only compiler memory barriers to restrict reordering. They give thread 0 no way to tell whether thread 32 has finished writing or reading.

### Two warps share two UB slots

Now each thread copies one input and reads both its own value and its partner's. This division of work reduces the number of integers copied to 64 per batch. The two kernels below write three batches into slots A, B and A. Each iteration writes batch `i` before computing batch `i - 1`. The first iteration only writes and the last only computes.

**Native Ascend C**

```cpp
__global__ void pair_sum_native(const int* x, int* y)
{
    __ubuf__ int buf[2][64];
    unsigned t = threadIdx.x;
    unsigned peer = t ^ 32;
    for (unsigned i = 0; i <= 3; ++i) {
        if (i < 3) {
            buf[i % 2][t] = x[64 * i + t];
        }
        if (i > 0) {
            unsigned k = i - 1;
            asc_syncthreads();  // Wait for both warps to finish writing before reading.
            y[64 * k + t] = buf[k % 2][t] + buf[k % 2][peer];
            asc_syncthreads();  // Wait for both warps to finish reading before reuse.
        }
    }
}
```

**ASC-STL block pipeline**

The caller reserves writable GM storage of the correct size and alignment for `State`. Thread 0 constructs the state. After a block synchronization, all threads pass the same pointer to create their own handles. Every thread both produces and consumes. The state tracks progress and the number of owners. The caller supplies the UB data slots and selects each one by taking the batch index modulo the slot count. The slot count is a compile-time constant from 1 to 255.

```cpp
using State = asc::pipeline_shared_state<asc::thread_scope_block, 2>;

__global__ void pair_sum_block(const int* x, int* y, State* state)
{
    __ubuf__ int buf[2][64];
    unsigned t = threadIdx.x;
    unsigned peer = t ^ 32;
    auto group = cooperative_groups::this_thread_block();
    if (t == 0) {
        ::new (state) State();
    }
    group.sync();
    auto p = asc::make_pipeline(group, state);

    for (unsigned i = 0; i <= 3; ++i) {
        if (i < 3) {
            p.producer_acquire();
            asc::memcpy_async(&buf[i % 2][t], x + 64 * i + t, sizeof(int), p);
            p.producer_commit();
        }
        if (i > 0) {
            unsigned k = i - 1;
            p.consumer_wait();
            y[64 * k + t] = buf[k % 2][t] + buf[k % 2][peer];
            p.consumer_release();
        }
    }
}
```

| Point in the loop | Native Ascend C above | Block pipeline |
| --- | --- | --- |
| Before thread 0 reads `buf[0][32]` written by thread 32 | The first `asc_syncthreads()` waits for all writers. | Each writer calls `producer_commit()`. Each reader calls `consumer_wait()` to wait for all commits for this batch in A. |
| Before thread 0 overwrites `buf[0][0]` for the third batch | The second `asc_syncthreads()` waits for all readers. | Each reader calls `consumer_release()` when done. The next `producer_acquire()` for A waits for all releases from the previous use of A. |

After releasing A, thread 0 can do unrelated work while thread 32 is still reading A. The caller selects the addresses. The pipeline tracks readiness and reuse for each slot and preserves commit order. After the third batch is committed to A, the next wait still refers to the second batch in B.

## How the block tracks readiness and reuse

Each handle keeps separate producer and consumer positions. Each slot has two cumulative counters in GM, both initially zero. For A, the first batch becomes readable at 64 commits. The third batch can overwrite A at 64 releases and becomes readable at 128 commits. B has independent counters.

- On commit or release, each thread executes `asc_threadfence()` before incrementing the corresponding counter with `asc_atomic_add`. When the active lanes of a warp update the same counter, one lane adds the active lane count.
- Producers check releases and consumers check commits. An untimed wait polls with `asc_atomic_add(counter, 0u)`. When the active lanes of a warp wait on the same counter and target, one lane polls for them. Once the target is reached, each thread executes `asc_threadfence()` before returning. Compiler memory barriers surround each fence.

After `consumer_wait()` returns, the waiting thread sees the participating threads' writes to ordinary GM and shared UB before their commits for that stage. This guarantee applies within the block. Each participant must finish waiting for and releasing the final batch before quitting explicitly or through the destructor. Reuse or reconstruct the shared state only after all participants have quit.

Handles support move construction only. The shared state cannot be copied or moved. Threads can advance at different rates but must follow the same stage order. When all slots are occupied, consume and release the oldest batch before acquiring another. If everyone waits for a free slot, nobody can release one. A thread waiting for a different branch must allow that branch to run.

## Copies within a stage

Between acquisition and commit, a producer may call `asc::memcpy_async` multiple times. All six overloads currently copy synchronously from GM to UB in the calling block and return `asc::async_contract_fulfillment::none`. The `async` value is reserved for hardware asynchronous copies. Double buffering alone does not overlap hardware transfers with computation.

- The four `memcpy_async(group, dst, src, bytes, pipe)` overloads split the bytes among the threads of a complete `cooperative_groups::thread_block`. All threads supply the same range in the same order with their own handles. They execute `group.sync()` before returning, even for a zero-byte copy.
- The two `memcpy_async(dst, src, bytes, pipe)` overloads copy the calling thread's range. Concurrent writes must be disjoint. Both pipeline examples above use this form. In the block example, the stage operations coordinate access to the shared data.

Both forms take pointers to the same trivially copyable element type or `void` pointers. Pass a byte count as `asc::std::size_t` or `asc::aligned_size_t<A>`. The alignment `A` must be a positive power of two and at least `alignof(T)` for typed copies.

Supply valid, disjoint ranges of sufficient capacity and use distinct storage for occupied slots. Keep the source stable until the copy completes and the destination available until every reader releases it. Direct accesses through UB pointers must follow the same rules.

## Timed waits

For a block pipeline, define `asc_stl_lib_experimental_simt_clock_hz` consistently across translation units to enable `consumer_wait_for`. Use the verified stable SIMT counter frequency in Hz for the device configuration. Positive durations round up to a whole tick, up to 2⁶³ − 1 ticks. `consumer_wait_until` reads `Clock::now()` on the device and compares it to the deadline.

Both calls first check the current stage. Success returns `true` with the same visibility as `consumer_wait()`. A nonpositive duration or expired deadline permits just one check. A timeout returns `false` without advancing the consumer position. Retry and wait for success before reading or releasing.

For a thread pipeline both timed waits perform an ordinary wait and return `true`. Its `quit()` also returns `true`.

## Waiting for earlier batches and using a block barrier

For a thread pipeline, `asc::pipeline_consumer_wait_prior<N>(pipe)` waits for batches preceding the latest N batches. Zero waits for all batches. All current copies have already completed on return. `asc::pipeline_producer_commit(pipe, barrier)` associates prior copies with a block barrier. Each participant still owes its normal arrival. Other participants must successfully wait on the barrier before reading.

This header uses `memory_scope` from `<asc/atomic>`. With the experimental atomic header, `thread_scope_thread` corresponds to `memory_scope::thread`. Older atomic headers name only block and device scopes. Use `asc::thread_scope_thread` with either header.

## Preconditions and results

A block pipeline needs valid shared state. After a move or `quit()`, the old handle may only be destroyed. With checks enabled, moving from it again, passing it to any `memcpy_async` overload (even for zero bytes), producing, consuming or quitting through it terminates execution. Timed waits still return `false` on timeout. Only the last owner of a block pipeline gets `true` from `quit()`.

With assertions enabled, `aligned_size_t<A>` checks that the byte count is a multiple of `A`. Before a nonempty aligned copy, `memcpy_async` checks the source address, destination address and actual byte count against `A`. A UB offset of zero satisfies the alignment check. Zero-byte copies skip address checks and data accesses. Every thread must still participate in a group copy.

The [ring buffer example](../../test/pipeline/ring.asc) transfers ownership twice and uses the final handle for all six copy overloads.

Define `asc_stl_lib_enable_device_assertions` before including headers to terminate on a precondition violation. Checks are off by default. The caller must always meet the preconditions.

## Implementation and tests

[Stage operations for both scopes](../../include/asc/__pipeline/stages.h) · [Counters and fences](../../include/asc/__pipeline/state.h) · [Copies](../../include/asc/__pipeline/copy.h)

[Design #105](https://gitcode.com/cann/asc-stl/issues/105) · [Thread pipeline and block barrier](../../test/pipeline/contract.asc) · [Double buffering](../../test/pipeline/ring.asc) · [Cross-warp handoff](../../test/pipeline/handoff.asc) · [Timed waits](../../test/pipeline/timed.asc)
