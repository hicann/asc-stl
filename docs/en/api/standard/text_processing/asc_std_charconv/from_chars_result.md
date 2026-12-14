# asc::std::from_chars_result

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

`asc::std::from_chars_result` holds the position where character parsing stopped and the error status.

Standard semantics reference: [cppreference `charconv`](https://en.cppreference.com/w/cpp/header/charconv).

## Declaration

```cpp
namespace asc::std {
struct from_chars_result;
} // namespace asc::std
```

## Constraints

- Supports all standard signed/unsigned integer types and bases 2 through 36.
- In AI Core SIMD programming, the buffer must be a plain char pointer in the local or generic address space.

## Example

### SIMT programming: Resume parsing tensor coordinates at the stop pointer

A five-character record contains a decimal row, a colon and a decimal column. The first result’s `ptr` locates the separator. The second conversion starts immediately after it. A thread writes the coordinate pair on success and two −1 values on error. Records `"12:34"`, `"7:005"` and `"1x:34"` give `[12, 34]`, `[7, 5]` and `[-1, -1]`.

Launch a one-dimensional grid with at least `count` threads and use separate input and output buffers. Threads beyond the task count return immediately.

```cpp
#include <asc/std/charconv>
#include <asc/std/cstddef>

__global__ void parse_tensor_coordinates(const char* records, int* coords, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const char* first = records + 5 * i;
    const char* last = first + 5;
    unsigned row = 0, col = 0;
    const asc::std::from_chars_result r = asc::std::from_chars(first, last, row);
    bool valid = r && r.ptr < last && *r.ptr == ':';
    if (valid) {
        const auto c = asc::std::from_chars(r.ptr + 1, last, col);
        valid = c && c.ptr == last;
    }
    coords[2 * i] = valid ? static_cast<int>(row) : -1;
    coords[2 * i + 1] = valid ? static_cast<int>(col) : -1;
}
```

## Related APIs

- [API list for this header](asc_std_charconv.md)
