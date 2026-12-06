# asc::std::as_writable_bytes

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

Header: `<asc/std/span>`.

`asc::std::as_writable_bytes` converts a writable span to a writable byte view without owning the storage.

Standard semantics reference: [cppreference `span`](https://en.cppreference.com/w/cpp/header/span).

## Function Prototype

```cpp
namespace asc::std {
template<class T, size_t Extent>
constexpr auto as_writable_bytes(span<T, Extent> value) noexcept
    -> span<byte, Extent == dynamic_extent ? dynamic_extent : Extent * sizeof(T)>;
}
```

## Parameters

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `T` | The element type of the span; the byte view length is computed from the element count and sizeof(T). |
| `Extent` | The compile-time element count of the span; when it is dynamic_extent, the byte view length is also dynamic. |

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `value` | Input | The source span to convert; its element storage is reinterpreted as writable bytes (`span<byte>`), and writing through the byte view modifies the source elements. |

## Return Value

| Return type | Description |
| --- | --- |
| `span<byte, N>` | A byte view of the same storage, with length `value.size_bytes()`. |

## Constraints

The input `value` may have fixed or dynamic extent. In the return type, `N` is `Extent * sizeof(T)` for a fixed extent and `dynamic_extent` otherwise. The underlying storage must stay valid for as long as the byte view is used.Elements must be writable and neither const nor volatile.

## Example

For a single-core launch, `out` must hold at least 4 `int` values. The element type must be writable. The span object itself may be const. The fixed and dynamic byte views update one byte each, so the original array now holds 255 and 0. Its empty suffix also admits a writable byte view. Expected output: `[255, 0, 2, 1]`.

```cpp
#include <asc/std/span>
#include <asc/std/type_traits>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_span_as_writable_bytes(__gm__ int* out)
{
    unsigned char input[] = {0x11, 0x22};
    s::span<unsigned char, 2> fixed(input);
    s::span<unsigned char> dynamic = fixed;
    const auto fixed_copy = fixed;
    auto bytes = s::as_writable_bytes(fixed_copy);
    auto runtime_bytes = s::as_writable_bytes(dynamic);
    static_assert(s::is_same_v<decltype(bytes), s::span<s::byte, 2>>);
    static_assert(s::is_same_v<decltype(runtime_bytes), s::span<s::byte>>);
    bytes.front() = s::byte{0xff};
    runtime_bytes.back() = s::byte{0};
    out[0] = input[0];
    out[1] = input[1];
    out[2] = bytes.size();
    out[3] = s::as_writable_bytes(dynamic.last(0)).empty();
}
```

## Related APIs

- [API list for this header](asc_std_span.md)
