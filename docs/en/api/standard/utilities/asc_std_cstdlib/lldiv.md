# asc::std::lldiv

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

Header: `<asc/std/cstdlib>`.

`asc::std::lldiv` computes both the integer quotient and remainder and returns the corresponding result structure.

Standard semantics reference: [cppreference `cstdlib`](https://en.cppreference.com/w/cpp/header/cstdlib).

## Function Prototype

```cpp
namespace asc::std {
constexpr lldiv_t lldiv(long long numerator, long long denominator) noexcept;
} // namespace asc::std
```

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `numerator` | Input | The dividend, of type `long long`. |
| `denominator` | Input | The divisor, of type `long long`. |

## Return Value

| Return type | Description |
| --- | --- |
| `lldiv_t` | `quot` holds the quotient and `rem` the remainder. Both have type `long long`. |

## Constraints

The divisor must be nonzero and the quotient representable. Assertions diagnose division by zero and division of the signed minimum by `-1`. With assertions disabled, a zero divisor is still treated as `1`.

## Example

### SIMT · Split long sequence positions into window and offset

Add a sequence base of `2^32` to each nonnegative position in this batch. Output the absolute window index and position in the window. Each thread handles one record in a one-dimensional grid. Input `[0, 15, 16, 35]` produces consecutive output words `[268435456, 0, 268435456, 15, 268435457, 0, 268435458, 3]`.

```cpp
#include <asc/std/cstdlib>
#include <asc/std/cstddef>

__global__ void sequence_windows(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const long long position = (1LL << 32) + input[i];
    const asc::std::lldiv_t location = asc::std::lldiv(position, 16LL);
    output[2 * i] = static_cast<int>(location.quot);
    output[2 * i + 1] = static_cast<int>(location.rem);
}
```

## Related APIs

- [API list for this header](asc_std_cstdlib.md)
