# asc::std::ldiv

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

`asc::std::ldiv` computes both the integer quotient and remainder and returns the corresponding result structure.

Standard semantics reference: [cppreference `cstdlib`](https://en.cppreference.com/w/cpp/header/cstdlib).

## Function Prototype

```cpp
namespace asc::std {
constexpr ldiv_t ldiv(long numerator, long denominator) noexcept;
} // namespace asc::std
```

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `numerator` | Input | The dividend, of type `long`. |
| `denominator` | Input | The divisor, of type `long`. |

## Return Value

| Return type | Description |
| --- | --- |
| `ldiv_t` | `quot` holds the quotient and `rem` the remainder. Both have type `long`. |

## Constraints

The divisor must be nonzero and the quotient representable. Assertions diagnose division by zero and division of the signed minimum by `-1`. With assertions disabled, a zero divisor is still treated as `1`.

## Example

### SIMT · Split millisecond timestamps

Input is nonnegative milliseconds since this batch started. Output whole seconds and remaining milliseconds. Each thread handles one record in a one-dimensional grid. Input `[9, 999, 1000, 2504]` produces consecutive output words `[0, 9, 0, 999, 1, 0, 2, 504]`.

```cpp
#include <asc/std/cstdlib>
#include <asc/std/cstddef>

__global__ void split_timestamps(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const long position = input[i];
    const asc::std::ldiv_t location = asc::std::ldiv(position, 1000L);
    output[2 * i] = static_cast<int>(location.quot);
    output[2 * i + 1] = static_cast<int>(location.rem);
}
```

## Related APIs

- [API list for this header](asc_std_cstdlib.md)
