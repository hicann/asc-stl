# asc::std::chrono::duration_values::min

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

Header: `<asc/std/chrono>`.

`asc::std::chrono::duration_values::min` returns the smallest value allowed by this type.

Standard semantics reference: [cppreference `chrono`](https://en.cppreference.com/w/cpp/header/chrono).

## Function Prototype

Member of: [`asc::std::chrono::duration_values`](chrono_duration_values.md).

```cpp
// Declaration excerpt from inside the asc::std::chrono::duration_values class; template parameters and other members are provided by the enclosing class.
[[nodiscard]] static constexpr Rep min() noexcept;
```

## Parameters

No parameters.

## Return Value

| Return type | Description |
| --- | --- |
| `Rep` | Returns the smallest value allowed by this type. |

## Constraints

- Provides value operations and the six explicit relational operators.

## Example

Each record supplies a known millisecond count. Step back one tick when the representation has room. Inputs [-20, 0, 30] produce [-21, -1, 29] in row order.

```cpp
#include <asc/std/chrono>
#include <asc/std/cstddef>

__global__ void schedule_chrono_duration_values_min(const int* input, int* output, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    using Bounds = asc::std::chrono::duration_values<int>;
    const int lag = input[row];
    output[row] = lag > Bounds::min() ? lag - 1 : lag;
}
```

## Related APIs

- [`asc::std::chrono::duration_values`](chrono_duration_values.md)
- [API list for this header](asc_std_chrono.md)
