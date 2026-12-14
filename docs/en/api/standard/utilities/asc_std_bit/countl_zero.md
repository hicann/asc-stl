# asc::std::countl_zero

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

Header: `<asc/std/bit>`.

`asc::std::countl_zero` counts the number of consecutive zero bits starting from the most significant bit.

Standard semantics reference: [cppreference `bit`](https://en.cppreference.com/w/cpp/header/bit).

## Function Prototype

```cpp
namespace asc::std {
template<class T> constexpr int countl_zero(T value) noexcept;
}
```

## Parameters

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `T` | Unsigned integer type of the input. |

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `value` | Input | The unsigned integer being queried; returns the number of binary digits of `T` when it is 0. |

## Return Value

| Return type | Description |
| --- | --- |
| `int` | The number of consecutive zero bits from the most significant end, or the width of T for zero. |

## Constraints

Use `unsigned char`, `unsigned short`, `unsigned int`, `unsigned long`, or `unsigned long long`. Targets with the 128-bit integer extension enabled also accept `__uint128_t`.

## Example

### SIMT programming: Measure the gap before the first active sample

Each row packs eight time samples, oldest first in the highest bit. A set bit marks activity. A thread returns the position of the first active sample. The result 8 denotes an entirely inactive row. Input `[0x00, 0x10, 0x80]` gives `[8, 3, 0]`.

Launch a one-dimensional grid with at least `count` threads and use separate input and output buffers. Threads beyond the task count return immediately.

```cpp
#include <asc/std/bit>
#include <asc/std/cstddef>

__global__ void leading_quiescent_samples(const unsigned char* activity, int* first_active, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    first_active[i] = asc::std::countl_zero(activity[i]);
}
```

## Related APIs

- [API list for this header](asc_std_bit.md)
