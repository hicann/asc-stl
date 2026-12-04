# asc::std::bit_cast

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

Header: `<asc/std/bit>`.

`asc::std::bit_cast` copies the object representation and obtains a value of the target type when the size and trivially copyable constraints are satisfied.

Standard semantics reference: [cppreference `bit`](https://en.cppreference.com/w/cpp/header/bit).

## Function Prototype

```cpp
namespace asc::std {
template<class To, class From> [[nodiscard]] constexpr To bit_cast(const From& fx) noexcept;
} // namespace asc::std
```

## Parameters

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `To` | Target type of the bit conversion; must be trivially copyable and the same size as the source type. |
| `From` | Source type of the bit conversion; must be trivially copyable and the same size as the target type. |

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `fx` | Input | A `const From&` referring to the object whose bits are read as a value of type `To`. |

## Return Value

| Return type | Description |
| --- | --- |
| `To` | Returns a new value of the target type with the same object representation. |

## Constraints

- `To` and `From` must satisfy `sizeof(To) == sizeof(From)` and both must be trivially copyable types.
- When the compiler provides `__builtin_bit_cast`, the call can be used in constant expressions; otherwise it is implemented via a `memcpy` fallback, in which case `To` must be default constructible.
- The prototype's `constexpr` qualifier is conditional on that compiler capability. Without it, runtime calls remain available, including the floating-point codecs used by `<asc/std/cmath>` and `<asc/std/complex>`; do not use such calls in a `static_assert`.

## Example

One AI Core writes to `out`, a global buffer with room for at least 2 `int`. On this target, float and unsigned are both 32 bits. The first call reads the bits of 1.0f as an integer. The second reads the integer bits as 2.0f. Both comparisons succeed. Expected output in order: `[1, 1]`.

```cpp
#include <asc/std/bit>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_bit_cast(__gm__ int* out)
{
    out[0] = s::bit_cast<unsigned>(1.0f) == 0x3f800000u;
    out[1] = s::bit_cast<float>(0x40000000u) == 2.0f;
}
```

## Related APIs

- [API list for this header](asc_std_bit.md)
