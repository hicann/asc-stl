# asc::std::countr_zero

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

`asc::std::countr_zero` counts the number of consecutive zero bits starting from the least significant bit.

Standard semantics reference: [cppreference `bit`](https://en.cppreference.com/w/cpp/header/bit).

## Function Prototype

```cpp
namespace asc::std {
template<class T> [[nodiscard]] constexpr int countr_zero(T value) noexcept;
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
| `int` | The number of consecutive zero bits from the least significant end, or the width of T for zero. |

## Constraints

Use `unsigned char`, `unsigned short`, `unsigned int`, `unsigned long`, or `unsigned long long`. Targets with the 128-bit integer extension enabled also accept `__uint128_t`. Check for zero before using the result as a bit index.

## Example

### SIMT programming: Locate the first nonzero column in a sparse row

One thread reads a 32-column row bitmap. Bit 0 is column 0 and a set bit denotes a nonzero entry. The trailing-zero count is the first occupied column index. An empty row returns −1 so the word width of 32 is never used as an index. Masks `[0x00, 0x28, 0x01]` give `[-1, 3, 0]`.

Launch a one-dimensional grid with at least `count` threads and use separate input and output buffers. Threads beyond the task count return immediately.

```cpp
#include <asc/std/bit>
#include <asc/std/cstddef>

__global__ void first_sparse_column(const unsigned* occupied, int* columns, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const unsigned mask = occupied[i];
    columns[i] = mask == 0 ? -1 : asc::std::countr_zero(mask);
}
```

## Related APIs

- [API list for this header](asc_std_bit.md)
