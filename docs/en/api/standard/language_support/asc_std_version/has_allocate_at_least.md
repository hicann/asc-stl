# CANN_ASC_STL_HAS_ALLOCATE_AT_LEAST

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

Include `<asc/std/version>` and test `CANN_ASC_STL_HAS_ALLOCATE_AT_LEAST` to find out whether you can request at least the specified number of elements from an allocator in the current configuration.

## Declaration

This integer macro takes no arguments. Use its name directly in `#if` in C++17 and later.

## Constraints

This release defines the macro as 1 in both C++17 and C++20.

## Example

Request two slots for the width and padding. The single-request allocator borrows two preallocated ints. The fallback uses those same slots directly. Inputs [3, 0, 9] produce [7, 4, 13].

```cpp
#include <asc/std/version>
#include <asc/std/cstddef>
#if CANN_ASC_STL_HAS_ALLOCATE_AT_LEAST
#include <asc/std/memory>
#endif

struct RowSlots {
    using value_type = int;
    int* slots;
    CANN_ASC_STL_API int* allocate(asc::std::size_t n) noexcept
    {
        return n == 2 ? slots : nullptr;
    }
};

__global__ void select_has_allocate_at_least(const int* input, int* output, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    int slots[2];
#if CANN_ASC_STL_HAS_ALLOCATE_AT_LEAST
    RowSlots allocator{slots};
    const auto pair = asc::std::allocate_at_least(allocator, 2);
    pair.ptr[0] = input[row];
    pair.ptr[1] = 4;
    output[row] = pair.ptr[0] + pair.ptr[1];
#else
    slots[0] = input[row];
    slots[1] = 4;
    output[row] = slots[0] + slots[1];
#endif
}
```

## Related APIs

- [Language Modes and Compatibility](../../../../guide/cpp_compatibility.md)
- [API list for this header](asc_std_version.md)
