# asc::std::nanf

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

Header: `<asc/std/cmath>`.

`asc::std::nanf` constructs a quiet NaN value; the applicable device-side scope is governed by the float and execution-location constraints on this page.

The available locations for this interface are Host and AI Core SIMT programming.

Standard semantics reference: [cppreference `cmath`](https://en.cppreference.com/w/cpp/header/cmath).

## Function Prototype

Each overload is available starting from C++17. Execution-location restrictions are described per prototype below; execution-location macros are omitted.

### Prototype 1

```cpp
namespace asc::std {
[[nodiscard]] float nanf(const char* tag) noexcept;
}
```

Available locations: Host, AI Core SIMT programming.

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `tag` | Input | Payload tag used to generate the quiet NaN (a null-terminated string); its content is mapped to the mantissa bits of the returned NaN, and an empty string means no specific payload. |

## Return Value

The return type is determined per prototype (`float`). Returns a quiet NaN of type float.

## Constraints

- In SIMT, `tag` must point to a null-terminated string and may be supplied at runtime. The payload uses the low 22 bits of a decimal value, an octal value prefixed by `0`, or a hexadecimal value prefixed by `0x` or `0X`. An empty or invalid tag produces a zero payload.

## Example

### SIMT programming: Compute missing normalized-result markers

Each SIMT thread processes one record. Example input [0, 2, 4] yields approximately [1, 0, 0].

```cpp
#include <asc/std/cmath>

__global__ void calculate_nanf(const float* input, float* output, unsigned count)
{
    using T = float;
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const T x = input[i];
    const T normalized = x == T(0) ? asc::std::nanf("") : T(1) / x;
    output[i] = static_cast<T>(asc::std::isnan(normalized));
}
```

## Related APIs

- [API list for this header](asc_std_cmath.md)
