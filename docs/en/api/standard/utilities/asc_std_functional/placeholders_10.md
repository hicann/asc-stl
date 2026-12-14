# asc::std::placeholders::_10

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

Header: `<asc/std/functional>`.

`asc::std::placeholders::_10` denotes the placeholder for the 10th argument of a bind-expression call.

Standard semantics reference: [cppreference `functional`](https://en.cppreference.com/w/cpp/header/functional).

## Declaration

The following is the placeholder object declaration; `__ph` is the implementation type, and the caller uses `placeholders::_10` directly without naming its type.

```cpp
namespace asc::std::placeholders {
inline constexpr __ph<10> _10{};
}
```

## Constraints

- Standard callable objects and pointer-to-member forms are supported.

## Example

### SIMT programming: Select descriptor field 10

Each record contains ten integer fields. Bind the placeholder to an identity projection, then invoke it with the ten fields.

```cpp
#include <asc/std/functional>

namespace functional_placeholders_10 {
CANN_ASC_STL_API int apply(const int* fields)
{
    auto select = asc::std::bind(asc::std::identity{}, asc::std::placeholders::_10);
    return select(fields[0], fields[1], fields[2], fields[3], fields[4], fields[5], fields[6], fields[7], fields[8], fields[9]);
}
}

__global__ void apply_placeholders_10(const int* fields, int* output, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i < count) {
        output[i] = functional_placeholders_10::apply(fields + 10 * i);
    }
}
```

## Related APIs

- [API list for this header](asc_std_functional.md)
