# asc::std::nullptr_t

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

Header: `<asc/std/cstddef>`.

`asc::std::nullptr_t` The type of the null pointer literal nullptr, which converts to a null object pointer or member pointer.

Standard semantics reference: [cppreference `cstddef`](https://en.cppreference.com/w/cpp/header/cstddef).

## Declaration

```cpp
namespace asc::std {
using nullptr_t = decltype(nullptr);
} // namespace asc::std
```

## Constraints

The type itself is distinct from a pointer type. A conversion yields the null value of the target pointer type.

## Example

### SIMT programming: Specialize the missing-mask path

A masked threshold operator can restrict work to selected elements or process the whole input. The pointer overload reads the element’s mask; the `asc::std::nullptr_t` overload enables the element unconditionally. The literal `nullptr` selects the latter path here. One thread thresholds one integer at 5. Input `[4, 5, 9]` gives `[0, 1, 1]`.

Launch a one-dimensional grid with at least `count` threads. Use separate buffers with `count` input elements and `count` output elements.

```cpp
#include <asc/std/cstddef>

__aicore__ inline bool enabled_at(const unsigned char* mask, asc::std::size_t i)
{
    return mask[i] != 0;
}

__aicore__ inline bool enabled_at(asc::std::nullptr_t, asc::std::size_t)
{
    return true;
}

__global__ void threshold_without_mask(const int* input, unsigned char* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    output[i] = enabled_at(nullptr, i) && input[i] >= 5 ? 1 : 0;
}
```

## Related APIs

- [API list for this header](asc_std_cstddef.md)
