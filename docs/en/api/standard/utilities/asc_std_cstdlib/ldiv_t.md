# asc::std::ldiv_t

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

Header: `<asc/std/cstdlib>`.

`asc::std::ldiv_t` stores the quotient and remainder of `long` division.

Standard semantics reference: [cppreference `cstdlib`](https://en.cppreference.com/w/cpp/header/cstdlib).

## Declaration

```cpp
namespace asc::std {
struct ldiv_t {
    long quot;
    long rem;
};
} // namespace asc::std
```

## Constraints

The declaration shows the members when the library supplies its own result structure. A hosted configuration can import the system type. Access both fields by name so the example works with either layout.

## Example

### SIMT · Locate bytes in fixed-size feature records

Each record occupies 12 bytes. Split byte offsets into a record index and offset for later decoding. Each thread handles one record in a one-dimensional grid. Input `[0, 11, 12, 38]` produces consecutive output words `[0, 0, 0, 11, 1, 0, 3, 2]`.

```cpp
#include <asc/std/cstdlib>
#include <asc/std/cstddef>

__global__ void record_locations(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const long position = input[i];
    const asc::std::ldiv_t location = asc::std::ldiv(position, 12L);
    output[2 * i] = static_cast<int>(location.quot);
    output[2 * i + 1] = static_cast<int>(location.rem);
}
```

## Related APIs

- [API list for this header](asc_std_cstdlib.md)
