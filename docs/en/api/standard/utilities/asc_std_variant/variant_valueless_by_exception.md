# asc::std::variant::valueless_by_exception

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

Header: `<asc/std/variant>`.

`asc::std::variant::valueless_by_exception` determines whether the variant currently has no active alternative.

Standard semantics reference: [cppreference `variant`](https://en.cppreference.com/w/cpp/header/variant).

## Function Prototype

Member of: [`asc::std::variant`](variant.md).

```cpp
// Excerpt of the declaration inside class asc::std::variant; template parameters and other members are provided by the owning class.
[[nodiscard]] constexpr bool valueless_by_exception() const noexcept;
```

## Parameters

No parameters.

## Return Value

| Return type | Description |
| --- | --- |
| `bool` | Returns `true` when there is no active alternative, `false` otherwise. |

## Constraints

- On Host, a failure after the old alternative has been destroyed leaves `index() == variant_npos` and `get_if` returns a null pointer. When copy assignment prepares the new value before destroying the old one, a failed copy preserves the old index.
- An object with no active alternative can be destroyed and recovered through a successful construction or assignment; the presence of the corresponding active value must be confirmed before reading the value or calling `visit`.

- Alternative types on the device side and the selected construction, assignment, and swap operations must not throw.

## Example

### Host · Recover after a failed host layout change

On the host, switch an integer layout to a checked width. A zero width throws during construction. Confirm the valueless state and sentinel index, then recover an active integer layout.

```cpp
#include <asc/std/variant>

struct InvalidLayout {};
struct CheckedWidth {
    explicit CheckedWidth(int width)
    {
        if (width <= 0) {
            throw InvalidLayout{};
        }
    }
};

bool recover_host_layout_variant_valueless_by_exception()
{
    asc::std::variant<int, CheckedWidth> layout(8);
    try {
        layout.emplace<1>(0);
        return false;
    } catch (const InvalidLayout&) {
        const bool missing = layout.valueless_by_exception() && layout.index() == asc::std::variant_npos;
        layout.emplace<0>(4);
        return missing && asc::std::get<int>(layout) == 4;
    }
}
```

## Related APIs

- [`asc::std::variant`](variant.md)
- [API list for this header](asc_std_variant.md)
