# asc::std::from_chars_result::operator bool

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

`asc::std::from_chars_result::operator bool` returns whether the conversion completed without an error: true when `ec == errc{}`, supporting the `if (r)` and `r ? a : b` idioms.

Standard semantics reference: [cppreference `charconv`](https://en.cppreference.com/w/cpp/header/charconv).

## Function Prototype

```cpp
explicit asc::std::from_chars_result::operator bool() const noexcept;
```

## Parameters

No parameters.

## Return Value

| Return type | Description |
| --- | --- |
| `bool` | true when ec equals errc{} (no conversion error). |

## Constraints

- The result is true if and only if the error code equals a default-constructed errc.

## Example

### SIMT programming: Mark complete numeric fields

A thread checks one three-character integer feature. Converting the parse result to bool tests for a successful numeric prefix. Checking its end pointer enforces complete consumption. Fields `["042", "42x", "x42"]` yield the mask `[1, 0, 0]`.

Launch a one-dimensional grid with at least `count` threads and use separate input and output buffers. Threads beyond the task count return immediately.

```cpp
#include <asc/std/charconv>
#include <asc/std/cstddef>

__global__ void mark_complete_fields(const char* fields, unsigned char* complete, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const char* first = fields + 3 * i;
    int feature = 0;
    const auto parsed = asc::std::from_chars(first, first + 3, feature);
    complete[i] = parsed && parsed.ptr == first + 3;
}
```

## Related APIs

- [API list for this header](asc_std_charconv.md)
