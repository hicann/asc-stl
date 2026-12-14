# asc::std::is_constant_evaluated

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

Header: `<asc/std/type_traits>`.

`asc::std::is_constant_evaluated` determines whether the current call is during constant evaluation.

Standard semantics reference: [cppreference `type_traits`](https://en.cppreference.com/w/cpp/header/type_traits).

## Function Prototype

```cpp
namespace asc::std {
[[nodiscard]] constexpr bool is_constant_evaluated() noexcept;
} // namespace asc::std
```

## Parameters

No parameters.

## Return Value

| Return type | Description |
| --- | --- |
| `bool` | Returns `true` when the condition holds and `false` otherwise. |

## Constraints

- Compiler built-in capability is preferred.
- When the compiler has no corresponding built-in capability, this implementation conservatively returns `false` and cannot recognize constant evaluation; this fallback does not have the full standard detection semantics.

## Example

### SIMT programming: Reuse stride calculation at compile time and runtime

A one-dimensional grid distributes paired inputs. One active thread reads both values at the same position and writes the result using the type rule shown.

```cpp
#include <asc/std/type_traits>

namespace traits_is_constant_evaluated {
template<class T>
CANN_ASC_STL_API constexpr T evaluate(T x, T y)
{
    return asc::std::is_constant_evaluated() ? x * T(2) : x + x;
}
}

__global__ void run_is_constant_evaluated(const int* left, const int* right,
                          int* output, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i < count) {
        output[i] = traits_is_constant_evaluated::evaluate(left[i], right[i]);
    }
}
```

## Related APIs

- [API list for this header](asc_std_type_traits.md)
