# __alignas_is_defined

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

Include `<asc/std/cstdalign>`.

`__alignas_is_defined` is a C++17 compatibility macro. Use `alignas(16)` to request 16-byte alignment and `alignof(T)` to read the alignment of type `T` in bytes. These language features are available in both C++17 and C++20.

## Declaration

When first defined in C++17, the macro expands to the integer constant 1. Use its name without parentheses.

```cpp
#define __alignas_is_defined 1
```

## Constraints

In C++20 you can still include the header. It leaves the macro undefined unless there was a previous definition, which is preserved in either mode.

## Example

### SIMT · Align workspace offsets for tile descriptors

One thread rounds each candidate byte offset up to the alignment of the descriptor type. Offsets range from 0 to `INT_MAX-15`. When the C++17 compatibility macro is visible, check its value at compile time. Both standards obtain alignment from `alignof`. A one-dimensional grid covers `count` records. `[0, 1, 16, 17]` gives `[0, 16, 16, 32]`.

```cpp
#include <asc/std/cstdalign>
#include <asc/std/cstddef>

__global__ void descriptor_offsets(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    struct alignas(16) Descriptor {
        unsigned start, length;
    };
#if defined(__alignas_is_defined)
    static_assert(__alignas_is_defined == 1);
#endif
    constexpr unsigned alignment = alignof(Descriptor);
    const unsigned offset = static_cast<unsigned>(input[i]);
    output[i] = static_cast<int>((offset + alignment - 1) / alignment * alignment);
}
```

## Related APIs

- [API list for this header](asc_std_cstdalign.md)
