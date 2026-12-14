# asc::std::formatted_size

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

Header: `<asc/std/format>`.

`asc::std::formatted_size` computes the number of characters required by the formatted result without writing to an output buffer.

This interface is provided starting from C++20+ mode.

Standard semantics reference: [cppreference `format`](https://en.cppreference.com/w/cpp/header/format).

## Function Prototype

```cpp
namespace asc::std {
template<class... Args> constexpr size_t formatted_size(format_string<Args...> format, Args&&... args) noexcept;
} // namespace asc::std
```

## Parameters

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `Args` | List of argument types to format, deduced from args. |

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `format` | Input | Compile-time validated format string; the replacement fields and format specifiers match the corresponding arguments in args. |
| `args` | Input | Values corresponding to the replacement fields of the format string; formatted according to their actual types. |

## Return Value

| Return type | Description |
| --- | --- |
| `size_t` | Returns the number of characters required to produce the full result with the given format. |

## Constraints

- Provided starting from C++20. Supports the default formats of bool, char, and C strings, as well as the default format and the d/x/X/o/b radix formats of standard integers other than bool/char.
- Escaped braces are supported and no dynamic allocation is performed; the format string and the arguments must satisfy the type and field requirements.
- Only the character count is computed; the return value does not include a terminating null character.
- Can be used on the Host, in AI Core SIMD programming, and in AI Core SIMT programming.

## Example

### SIMT programming · size variable-length text records

Each thread computes the storage required for one complete ASCII label. A later prefix sum can assign disjoint output segments. `formatted_size` counts payload characters. Add one for the terminator.

```cpp
#include <asc/std/format>
#include <asc/std/cstddef>

__global__ void size_tile_labels(const unsigned char* input, unsigned* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    output[i] = static_cast<unsigned>(asc::std::formatted_size("tile/{}", static_cast<unsigned>(input[i]))) + 1;
}
```

Both buffers contain `count` elements. For `[0, 42, 255]`, the labels are `tile/0`, `tile/42` and `tile/255`. Their required capacities are `[7, 8, 9]` bytes.

## Related APIs

- [API list for this header](asc_std_format.md)
