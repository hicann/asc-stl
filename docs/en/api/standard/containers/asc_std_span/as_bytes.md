# asc::std::as_bytes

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

`asc::std::as_bytes` converts a span to a read-only byte view without owning the storage.

Standard semantics reference: [cppreference `span`](https://en.cppreference.com/w/cpp/header/span).

## Function Prototype

```cpp
namespace asc::std {
template<class T, size_t Extent>
constexpr auto as_bytes(span<T, Extent> value) noexcept
    -> span<const byte, Extent == dynamic_extent ? dynamic_extent : Extent * sizeof(T)>;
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
| `value` | Input | The source span to convert; its element storage is reinterpreted as read-only bytes (`span<const byte>`), with no element copied. |

## Return Value

| Return type | Description |
| --- | --- |
| `span<const byte, N>` | A byte view of the same storage, with length `value.size_bytes()`. |

## Constraints

The input `value` may have fixed or dynamic extent. In the return type, `N` is `Extent * sizeof(T)` for a fixed extent and `dynamic_extent` otherwise. The underlying storage must stay valid for as long as the byte view is used.The input elements may be mutable or const, but must not be volatile.

## Example

For a single-core launch, `out` must hold at least 5 `int` values. The input can view const or writable elements. Its result always views const bytes. Three unsigned chars expose three bytes regardless of byte order. After changing the original array, the byte view reads 126. Two ints occupy 2×sizeof(int) bytes, and an empty input yields zero bytes. Expected output: `[0, 255, 126, 1, 1]`.

```cpp
#include <asc/std/span>
#include <asc/std/type_traits>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_span_as_bytes(__gm__ int* out)
{
    unsigned char input[] = {0x00, 0x5a, 0xff};
    s::span<const unsigned char, 3> fixed(input);
    s::span<unsigned char> dynamic(input);
    auto bytes = s::as_bytes(fixed);
    auto runtime_bytes = s::as_bytes(dynamic);
    static_assert(s::is_same_v<decltype(bytes), s::span<const s::byte, 3>>);
    static_assert(s::is_same_v<decltype(runtime_bytes), s::span<const s::byte>>);
    out[0] = s::to_integer<int>(bytes.front());
    out[1] = s::to_integer<int>(bytes.back());
    input[1] = 0x7e;
    out[2] = s::to_integer<int>(runtime_bytes[1]);
    int words[2]{};
    out[3] = s::as_bytes(s::span<int, 2>(words)).size() == 2 * sizeof(int);
    out[4] = s::as_bytes(dynamic.first(0)).empty();
}
```

## Related APIs

- [API list for this header](asc_std_span.md)
