# asc::std::atomic_ref

## Product Support

<!-- npu="950" id1 -->
- Ascend 950PR&950DT series products: Supported
<!-- end id1 -->
<!-- npu="A3" id2 -->
- Atlas A3 series products: Not supported
<!-- end id2 -->
<!-- npu="910b" id3 -->
- Atlas A2 series products: Not supported
<!-- end id3 -->
<!-- npu="310b" id4 -->
- Atlas 200I/500 A2 inference products: Not supported
<!-- end id4 -->
<!-- npu="310p" id5 -->
- Atlas inference series products AI Core: Not supported
<!-- end id5 -->
<!-- npu="310p" id6 -->
- Atlas inference series products Vector Core: Not supported
<!-- end id6 -->
<!-- npu="910" id7 -->
- Atlas training series products: Not supported
<!-- end id7 -->

## Description

Header: `<asc/std/atomic>`.

`asc::std::atomic_ref` performs atomic operations on an existing object in a non-owning way.

This interface is available in Host and AI Core SIMT programming.

Standard semantics reference: [cppreference `atomic`](https://en.cppreference.com/w/cpp/header/atomic).

## Declaration

```cpp
namespace asc::std {
template<class T> class atomic_ref;
} // namespace asc::std
```

## Constraints

- Unqualified `T` must match `__INT32_TYPE__`, `__UINT32_TYPE__`, `__INT64_TYPE__`, or `__UINT64_TYPE__` exactly. Equal width alone is insufficient.

- The object must outlive all `atomic_ref` instances bound to it. Access it only through `atomic_ref` while any such reference exists.
- In pure SIMT, place shared 32-bit and 64-bit integers in GM and initialize them before concurrent access.

## Member functions

The following members are available on Host and in SIMT. Exchange and fetch operations return the previous value. Failed comparisons update `expected` with the observed value.

```cpp
explicit atomic_ref(T& value) noexcept;
atomic_ref(const atomic_ref&) noexcept = default;
atomic_ref& operator=(const atomic_ref&) = delete;
bool is_lock_free() const noexcept;
T load(memory_order order = memory_order_seq_cst) const noexcept;
void store(T value, memory_order order = memory_order_seq_cst) const noexcept;
T operator=(T value) const noexcept;
T exchange(T value, memory_order order = memory_order_seq_cst) const noexcept;
bool compare_exchange_strong(T& expected, T desired, memory_order success, memory_order failure) const noexcept;
bool compare_exchange_strong(T& expected, T desired, memory_order order = memory_order_seq_cst) const noexcept;
bool compare_exchange_weak(T& expected, T desired, memory_order success, memory_order failure) const noexcept;
bool compare_exchange_weak(T& expected, T desired, memory_order order = memory_order_seq_cst) const noexcept;
T fetch_add(T value, memory_order order = memory_order_seq_cst) const noexcept;
T fetch_sub(T value, memory_order order = memory_order_seq_cst) const noexcept;
T fetch_and(T value, memory_order order = memory_order_seq_cst) const noexcept;
T fetch_or(T value, memory_order order = memory_order_seq_cst) const noexcept;
T fetch_xor(T value, memory_order order = memory_order_seq_cst) const noexcept;
```

## Example

### SIMT programming: Update an existing tile counter

Threads 0 and 1 create separate atomic_ref views of the same global word. The first two outputs are the operation results and the last is the final state. Input [2,4,8] gives [2,6,14].

Use one one-dimensional block of 32 threads and one separate, naturally aligned global int for state. After initialization all concurrent access uses atomic_ref.

```cpp
#include <asc/std/atomic>
#include "simt_api/asc_simt.h"

__global__ void atomic_ref_kernel(const int* input, int* output, int* state)
{
    const unsigned lane = threadIdx.x;
    if (lane == 0) {
        *state = input[0];
    }
    asc_syncthreads();
    if (lane == 0) {
        const asc::std::atomic_ref<int> word(*state);
        output[0] = word.fetch_add(input[1], asc::std::memory_order_relaxed);
    }
    asc_syncthreads();
    if (lane == 1) {
        const asc::std::atomic_ref<int> word(*state);
        output[1] = word.fetch_add(input[2], asc::std::memory_order_relaxed);
        output[2] = word.load();
    }
}
```

## Related APIs

- [API list for this header](asc_std_atomic.md)
