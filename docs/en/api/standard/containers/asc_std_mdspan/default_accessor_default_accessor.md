# asc::std::default_accessor::default_accessor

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

Header: `<asc/std/mdspan>`.

`asc::std::default_accessor::default_accessor` initializes a `default_accessor` object with the construction forms listed on this page.

Standard semantics reference: [cppreference `mdspan`](https://en.cppreference.com/w/cpp/header/mdspan).

## Function Prototype

### Prototype 1

```cpp
constexpr default_accessor() noexcept;
```

### Prototype 2

```cpp
template<class OtherElement> constexpr default_accessor(default_accessor<OtherElement> other) noexcept;
```

## Parameters

### Parameters of Prototype 1

No parameters.

### Parameters of Prototype 2

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `OtherElement` | The element type of the source accessor; the array pointer conversion must satisfy the element compatibility condition of the current accessor. |

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `other` | Input | The source object of the construction; this object is initialized from its corresponding members or underlying state, and an rvalue form may move that state. |

## Return Value

No return value.

## Constraints

- Host, AI Core SIMD programming, and AI Core SIMT programming are compatible with the plain pointer domain.

## Example

One thread handles each tile. Each input row holds four integer features. Extract the third channel into a sparse feature stream.  Inputs [10,20,30,40], [50,60,70,80] yield [30, 70].

```cpp
#include <asc/std/mdspan>
#include <asc/std/cstddef>

__global__ void tensor_default_accessor_default_accessor(const int* input, int* output, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    using Features = asc::std::default_accessor<const int>;
    asc::std::default_accessor<int> writable_policy;
    Features access(writable_policy);
    const int* first = input + 4 * row;
    output[row] = access.access(first, 2);
}
```

## Related APIs

- [API list for this header](asc_std_mdspan.md)
