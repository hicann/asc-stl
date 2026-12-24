# One-shot countdown within and across SIMT blocks

`<asc/latch>` provides `asc::latch<Scope>` in C++17 and C++20. Host code can include the header and query `max()`. Construction and synchronization require a pure SIMT kernel on Ascend 950PR or 950DT. Calls to these operations from Host code, mixed SIMT VFs or AIV control code are rejected at compile time.

## Choosing a scope

- Use `asc::memory_scope::block` for participants in one block. For example, warp leaders can publish partial sums in global memory (GM) or shared unified buffer (UB) storage for a consumer in the same block.
- Use `asc::memory_scope::device` for participants in the same kernel invocation on one device. Producers in different blocks can publish partial sums in GM. After a successful wait, readers can see the new values even if they read the same locations earlier.

For both scopes, construct one object in suitably aligned, writable GM and publish its initialization before use. Within a block, one thread can construct the latch before all threads call `asc_syncthreads()`. Across blocks, a preceding kernel in the same stream can initialize the latch. End all accesses before destruction or storage reuse. The object cannot be default-constructed, copied or moved.

## Public operations

| Member | Effect |
| --- | --- |
| `explicit latch(asc::std::ptrdiff_t expected) noexcept` | Set the number of outstanding work units, from zero through `max()`. |
| `static constexpr asc::std::ptrdiff_t max() noexcept` | Return the largest initial count, `2147483647`. |
| `void count_down(asc::std::ptrdiff_t update = 1) noexcept` | Atomically subtract the completed units and return. |
| `bool try_wait() const noexcept` | Return `true` when the observed count is zero and `false` otherwise. |
| `void wait() const noexcept` | Wait until the count reaches zero. |
| `void arrive_and_wait(asc::std::ptrdiff_t update = 1) noexcept` | Subtract the completed units, then wait. |

## Preconditions and results

An initial count of zero indicates completion. In that case the initialization step must publish the initial data. Each update must be nonnegative and fit the remaining count at the time of the decrement. Once complete, the latch stays open for repeated waits by any number of threads.

After `wait()` or `arrive_and_wait()` returns, or `try_wait()` returns `true`, the waiter can read the data each contributor wrote within the selected scope before its contribution. Both scopes use atomic compare-and-swap on the shared count. Both scopes use a device fence before the decrement and after observing zero. The block-scope guarantee covers only the current thread block. Device scope also invalidates the reader's data cache after observing zero.

Contributors must be able to run while others wait. A waiting branch can mask a contributor in the same warp. Waiting blocks can also occupy all execution resources and prevent a producer block from starting. Polling `try_wait()` in a loop has the same progress requirement.

Define `asc_stl_lib_enable_device_assertions` before including headers to terminate on a precondition violation. Checks are off by default. The caller must always meet the preconditions.

[Block and count boundary tests](../../test/latch/contract.asc) · [Cross-block GM handoff](../../test/latch/device.asc) · [Issue #104](https://gitcode.com/cann/asc-stl/issues/104)
