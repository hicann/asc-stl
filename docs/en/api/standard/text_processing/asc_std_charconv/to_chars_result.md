# asc::std::to_chars_result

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

Header: `<asc/std/charconv>`.

`asc::std::to_chars_result` holds the position where the character write stopped and the error status.

Standard semantics reference: [cppreference `charconv`](https://en.cppreference.com/w/cpp/header/charconv).

## Declaration

```cpp
namespace asc::std {
struct to_chars_result;
} // namespace asc::std
```

## Constraints

- Supports all standard signed/unsigned integer types and bases 2 through 36.
- In AI Core SIMD programming, the buffer must be a plain char pointer in the local or generic address space.

## Example

### SIMT programming: Append a separator to a numeric key

One thread builds a four-character key from a row ID in 0–999. It reserves up to three characters for decimal digits. The result’s `ptr` locates the end of those digits, where the thread appends a colon before padding with spaces. IDs `[7, 42, 123]` give `["7:  ", "42: ", "123:"]`.

Launch a one-dimensional grid with at least `count` threads and use separate input and output buffers. Threads beyond the task count return immediately.

```cpp
#include <asc/std/charconv>
#include <asc/std/cstddef>

__global__ void make_record_keys(const unsigned* ids, char* keys, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    char* first = keys + 4 * i;
    const asc::std::to_chars_result r = asc::std::to_chars(first, first + 3, ids[i]);
    if (r.ec == asc::std::errc{}) {
        *r.ptr = ':';
        for (char* p = r.ptr + 1; p != first + 4; ++p) {
            *p = ' ';
        }
    } else {
        for (unsigned col = 0; col < 4; ++col) {
            first[col] = '*';
        }
    }
}
```

## Related APIs

- [API list for this header](asc_std_charconv.md)
