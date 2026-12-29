# asc::std::array::at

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

Include `<asc/std/array>`.

Accesses an array element after checking that the index is less than the array length.

## Function Prototype

The following declarations are members of `array`.

For a mutable array.

```cpp
[[nodiscard]] constexpr reference at(size_type index);
```

For a const array.

```cpp
[[nodiscard]] constexpr const_reference at(size_type index) const;
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `index` | Input | Zero-based element index. |

## Return Value

Returns a reference to the selected element. A const array yields a read-only reference.

## Constraints

- These declarations require C++17 or later and a hosted, host-only translation unit with exceptions enabled and system `<stdexcept>` available. Leave `asc_stl_lib_disable_exceptions` undefined. These overloads are unavailable in freestanding builds, AI Core SIMD, pure SIMT and mixed translation units.
- Throws `std::out_of_range` if `index >= size()`. For `array<T, 0>`, both overloads throw for every index.

## Example

Set the second dimension to 32 and read it through a const reference. Index 2 is out of range. After catching the exception, verify that the dimensions are unchanged.

```cpp
#include <asc/std/array>
#include <stdexcept>

int main()
{
    asc::std::array<int, 2> dims{{16, 8}};
    dims.at(1) = 32;
    const auto& read = dims;
    try {
        dims.at(2) = 64;
    } catch (const std::out_of_range&) {
        return read.at(0) == 16 && read.at(1) == 32 ? 0 : 1;
    }
    return 2;
}
```

## Related APIs

- [`array`](array.md)
- [Array element access](array_element_access.md)
- [Header API list](asc_std_array.md)
