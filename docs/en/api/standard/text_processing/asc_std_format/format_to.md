# asc::std::format_to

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

`asc::std::format_to` validates the format string and performs fixed-length formatting within the caller's capacity or result-size constraints.

This interface is provided starting from C++20+ mode.

Standard semantics reference: [cppreference `format`](https://en.cppreference.com/w/cpp/header/format).

## Function Prototype

```cpp
namespace asc::std {
template<class... Args> constexpr char* format_to(char* output, format_string<Args...> format, Args&&... args) noexcept;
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
| `output` | Output | Output iterator that receives the formatted characters; a raw pointer must point to sufficiently writable storage. |
| `format` | Input | Compile-time validated format string; the replacement fields and format specifiers match the corresponding arguments in args. |
| `args` | Input | Values corresponding to the replacement fields of the format string; formatted according to their actual types. |

## Return Value

| Return type | Description |
| --- | --- |
| `char *` | Returns the position one past the last written character; it still points into the storage provided by output. No null character is appended automatically. |

## Constraints

- Assertions check the output pointer when writing a character.
- Provided starting from C++20. Supports the default formats of bool, char, and C strings, as well as the default format and the d/x/X/o/b radix formats of standard integers other than bool/char.
- Escaped braces are supported and no dynamic allocation is performed; the format string and the arguments must satisfy the type and field requirements.
- The caller is responsible for the writable buffer capacity and its lifetime; format_to requires the full capacity, and format_to_n writes at most max(count, 0) characters.
- Can be used on the Host, in AI Core SIMD programming, and in AI Core SIMT programming.

## Example

### SIMT programming · append a delimiter to a device diagnostic record

Each thread writes an ASCII record. Format an unsigned byte ID in decimal, then append a newline at the returned pointer. Each record has a separate eight-byte slot, exactly enough for `id=255`, a newline and a terminator.

```cpp
#include <asc/std/format>
#include <asc/std/cstddef>

__global__ void write_trace_rows(const unsigned char* input, char* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    char* first = output + 8 * i;
    char* end = asc::std::format_to(first, "id={}", static_cast<unsigned>(input[i]));
    *end++ = '\n';
    *end = '\0';
}
```

Use a one-dimensional grid covering `count` records. Input `[0, 255]` produces `"id=0\n"` and `"id=255\n"`.

### SIMD programming · write a diagnostic header per tile

Each vector core formats its tile index in the control section and transfers a 32-byte record from UB to GM. Allocate `32 × count` bytes at a 32-byte-aligned output address and launch `count` vector cores. Tiles 0 and 1 write `tile=0` and `tile=1`, respectively, with zero padding in each record.

```cpp
#include <asc/std/format>
#include <asc/std/cstddef>
#include "c_api/asc_simd.h"

__global__ __vector__ void write_tile_header(__gm__ unsigned char* headers, unsigned count)
{
    asc_init();
    const unsigned tile = static_cast<unsigned>(block_idx);
    if (tile >= count) {
        return;
    }
    char label[32] = {};
    asc::std::format_to(label, "tile={}", tile);
    __ubuf__ unsigned char row[32];
    for (unsigned j = 0; j < sizeof(row); ++j) {
        row[j] = static_cast<unsigned char>(label[j]);
    }
    asc_sync_notify(PIPE_S, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_S, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(headers + static_cast<asc::std::size_t>(tile) * sizeof(row), row, sizeof(row));
    asc_sync();
}
```

## Related APIs

- [API list for this header](asc_std_format.md)
