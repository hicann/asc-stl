# asc::std::aligned_alloc

## Product Support

<!-- npu="950" id1 -->
- Ascend 950PR&950DT series products: Host only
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

`asc::std::aligned_alloc` is provided by `<asc/std/cstdlib>`; it allocates memory by byte count and alignment value, and returns a null pointer when the alignment is not legal.

Standard semantics reference: [cppreference `cstdlib`](https://en.cppreference.com/w/cpp/header/cstdlib).

## Function Prototype

```cpp
namespace asc::std {
[[nodiscard]] void* aligned_alloc(size_t nbytes, size_t alignment) noexcept;
}
```

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `nbytes` | Input | The size in bytes, of type `size_t`. It must be a multiple of `alignment`. |
| `alignment` | Input | The alignment in bytes, of type `size_t`. Use a nonzero power of two supported by the host C library. |

## Return Value

| Return type | Description |
| --- | --- |
| `void*` | Returns the allocated address satisfying the alignment requirement on success, and nullptr on failure; it must be released via ::std::free. |

## Constraints

- For Host use only; the parameter order is byte count first, alignment second.
- `alignment` must be a nonzero power of two, and `nbytes` must be an integer multiple of `alignment`; `nullptr` is returned when these are not satisfied.
- The alignment requirements supported by the Host C library must also be satisfied; a successful allocation must be released by calling ::std::free.

## Host Example

Allocate 64 bytes with 32-byte alignment. On success, check the address and release the allocation with `std::free`.

```cpp
#include <asc/std/cstdlib>
#include <asc/std/cstdint>
#include <cstdlib>

bool example()
{
    void* pointer = asc::std::aligned_alloc(64, 32);
    if (pointer == nullptr) return false;
    const bool aligned = reinterpret_cast<asc::std::uintptr_t>(pointer) % 32 == 0;
    ::std::free(pointer);
    return aligned;
}
```

## Example

`out` points to global memory with room for 2 `int` values. aligned_alloc is available only on the host. For a fixed-size temporary buffer in a kernel, alignas(32) gives the local type 32-byte alignment. The object's lifetime ends at scope exit. The output records its alignment and the stored byte. Expected output: `[32, 7]`.

```cpp
#include <asc/std/cstdlib>

extern "C" __global__ __vector__ void example_cstdlib_aligned_alloc(__gm__ int* out)
{
    struct alignas(32) Block { unsigned char bytes[32]; };
    Block local{};
    local.bytes[0] = 7;
    out[0] = alignof(Block);
    out[1] = local.bytes[0];
}
```

Although 64 bytes is a multiple of the alignment 32, asc::std has no aligned_alloc declaration during device compilation, so this kernel fails to compile.

```cpp
#include <asc/std/cstdlib>

namespace s = asc::std;

extern "C" __global__ __vector__ void rejected_example_cstdlib_aligned_alloc(__gm__ int* out)
{
    void* storage = s::aligned_alloc(64, 32);
    out[0] = storage != nullptr;
}
```

## Related APIs

- [API list for this header](asc_std_cstdlib.md)
