# asc::std::popcount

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

`asc::std::popcount` counts the number of set binary bits.

Standard semantics reference: [cppreference `bit`](https://en.cppreference.com/w/cpp/header/bit).

## Function Prototype

```cpp
namespace asc::std {
template<class T> [[nodiscard]] constexpr int popcount(T value) noexcept;
} // namespace asc::std
```

## Parameters

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `T` | Unsigned integer type. |

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `value` | Input | The unsigned integer value to be counted; counts the number of bits set to 1 in its binary representation. |

## Return Value

| Return type | Description |
| --- | --- |
| `int` | The total number of bits set to one in the input. |

## Constraints

Use `unsigned char`, `unsigned short`, `unsigned int`, `unsigned long`, or `unsigned long long`. Targets with the 128-bit integer extension enabled also accept `__uint128_t`.

## Example

### SIMT programming: Compute Hamming distance between binary descriptors

Each thread reads a pair of adjacent 32-bit binary descriptors. XOR marks mismatches, and `popcount` counts them. Pairs `(0xa5, 0xa1)` and `(0x00, 0xff)` have distances 1 and 8. The input contains `2 × count` words.

Launch a one-dimensional grid with at least `count` threads and use separate input and output buffers. Threads beyond the task count return immediately.

```cpp
#include <asc/std/bit>
#include <asc/std/cstddef>

__global__ void hamming_distance(const unsigned* descriptors, int* distances, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const unsigned changed = descriptors[2 * i] ^ descriptors[2 * i + 1];
    distances[i] = asc::std::popcount(changed);
}
```

## Related APIs

- [API list for this header](asc_std_bit.md)

[Complete usage example](../../../../../../examples/standard/bit_flags/README_en.md).
