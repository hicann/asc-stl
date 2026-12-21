# asc::std::atomic_ref::fetch_xor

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

`asc::std::atomic_ref::fetch_xor` atomically performs a bitwise XOR and returns the value before the modification.

This interface is available in Host and AI Core SIMT programming.

Standard semantics reference: [cppreference `atomic`](https://en.cppreference.com/w/cpp/header/atomic).

## Function Prototype

```cpp
T asc::std::atomic_ref::fetch_xor(T value, asc::std::memory_order order = asc::std::memory_order_seq_cst) const noexcept;
```

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `value` | Input | The integer value bitwise-XORed with the current value of the target object. |
| `order` | Input | The memory order of this operation; the default is memory_order_seq_cst. |

## Return Value

| Return type | Description |
| --- | --- |
| `T` | Returns the value before the modification. |

## Constraints

- The object must outlive all `atomic_ref` instances bound to it. Access it only through `atomic_ref` while any such reference exists.
- In pure SIMT, place shared 32-bit and 64-bit integers in GM and initialize them before concurrent access.

## Example

### SIMT programming: Toggle global buffer-selection bits

Threads 0 and 1 create separate atomic_ref views of the same global word. The first two outputs are the operation results and the last is the final state. Input [3,1,6] gives [3,2,4].

Use one one-dimensional block of 32 threads and one separate, naturally aligned global int for state. After initialization all concurrent access uses atomic_ref.

```cpp
#include <asc/std/atomic>
#include "simt_api/asc_simt.h"

__global__ void atomic_ref_fetch_xor_kernel(const int* input, int* output, int* state)
{
    const unsigned lane = threadIdx.x;
    if (lane == 0) {
        *state = input[0];
    }
    asc_syncthreads();
    if (lane == 0) {
        const asc::std::atomic_ref<int> word(*state);
        output[0] = word.fetch_xor(input[1]);
    }
    asc_syncthreads();
    if (lane == 1) {
        const asc::std::atomic_ref<int> word(*state);
        output[1] = word.fetch_xor(input[2], asc::std::memory_order_relaxed);
        output[2] = word.load();
    }
}
```

## Related APIs

- [API list for this header](asc_std_atomic.md)
