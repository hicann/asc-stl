# asc::std::as_const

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

Header: `<asc/std/utility>`.

`asc::std::as_const` observes an existing object through a const lvalue reference without copying it.

Standard semantics reference: [cppreference `utility`](https://en.cppreference.com/w/cpp/header/utility).

## Function Prototype

```cpp
namespace asc::std {
template<typename T> [[nodiscard]] constexpr add_const_t<T>& as_const(T& value) noexcept;
} // namespace asc::std
```

## Parameters

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `T` | The type of the lvalue object being observed; it may already carry a const qualifier. |

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `value` | Input/Output | The object observed through a constant view; returns its const lvalue reference, and the object itself is neither modified nor copied. |

## Return Value

| Return type | Description |
| --- | --- |
| `add_const_t<T> &` | Returns a reference to the object; the referenced object must remain valid for as long as the reference is used. |

## Constraints

- Follows the standard constraints.
- forward_like preserves const/volatile qualification and value category.

## Example

### SIMT · Read layout fields through a const reference

After initializing the layout, read its stride and row via a const reference. One thread handles each record. Input `[[2,8],[5,4]]` gives `[[16],[20]]`.

```cpp
#include <asc/std/utility>
#include <asc/std/cstddef>

__global__ void tile_utility_as_const(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int* row = input + 2 * i;
    auto layout = asc::std::make_pair(row[0], row[1]);
    const auto& view = asc::std::as_const(layout);
    output[i] = view.first * view.second;
}
```

## Related APIs

- [API list for this header](asc_std_utility.md)
