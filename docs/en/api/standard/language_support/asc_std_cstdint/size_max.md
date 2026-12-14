# SIZE_MAX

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

Header: `<asc/std/cstdint>`.

`SIZE_MAX` is an integer constant expression for the maximum representable value of `size_t`.

Standard semantics reference: [cppreference `cstdint`](https://en.cppreference.com/w/cpp/header/cstdint).

## Declaration

This macro is provided by the platform header; the public header preserves its spelling and value and does not introduce an alternative macro name.

```cpp
#include <asc/std/cstdint>
```

## Constraints

When computing a buffer size, `count * sizeof(T)` exceeds the range of `size_t` if `count > SIZE_MAX / sizeof(T)`.

## Example

### SIMT programming: Compute record sizes with headers

Use a one-dimensional grid covering `count` tasks, with one task per active thread. Each record has an eight-byte header followed by a variable-length payload. Check the payload against `SIZE_MAX - 8` before adding. Zero marks overflow because every valid total is at least eight. `[0,1,SIZE_MAX-8,SIZE_MAX-7,SIZE_MAX]` produces `[8,9,SIZE_MAX,0,0]` without allocating those records.

```cpp
#include <asc/std/cstdint>
#include <asc/std/cstddef>

__global__ void record_byte_sizes(const asc::std::size_t* payload_sizes, asc::std::size_t* bytes, unsigned count)
{
    const auto i = static_cast<asc::std::uint64_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    constexpr asc::std::size_t header = 8;
    const auto payload = payload_sizes[i];
    bytes[i] = payload > SIZE_MAX - header ? 0 : payload + header;
}
```

## Related APIs

- [API list for this header](asc_std_cstdint.md)
