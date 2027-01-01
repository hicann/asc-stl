# asc::std::bitset::set(position, value)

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

Header `<asc/std/bitset>`.

Sets one bit to the chosen value, defaulting to one.

Available from C++17 in host-only translation units with exceptions enabled and a system `<stdexcept>` header. Defining `asc_stl_lib_disable_exceptions` or enabling freestanding mode disables this interface. It is also unavailable in AI Core SIMD, pure SIMT and mixed BiSheng translation units.

## Function Prototype

These declarations belong to `bitset`.

```cpp
constexpr bitset& set(size_t position, bool value = true);
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `position` | Input | Zero-based position. |
| `value` | Input | Use `true` to set the bit and `false` to clear it. |

## Return Value

Returns `*this` for chaining.

## Constraints

Position zero denotes the least significant bit. If `position >= Size`, the operation throws `std::out_of_range` and leaves the bitset unchanged. Every position is out of range when `Size == 0`.

## Example

### Host

Set two bits and explicitly clear the first of them.

```cpp
#include <asc/std/bitset>

int main()
{
    asc::std::bitset<4> mask;
    mask.set(1).set(3).set(1, false);
    return mask.to_ulong() == 8 ? 0 : 1;
}
```

## Related APIs

- [`bitset`](bitset.md)
- [`bitset::set()`](bitset_set.md)
- [Header API list](asc_std_bitset.md)
