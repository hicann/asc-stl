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

## Example

### Host · Allocate an aligned tile packing buffer

The host allocates 64 bytes for 16 weights with 32-byte alignment. Check the allocation before writing the first and last weights and releasing the storage. This interface takes the byte count before the alignment.

```cpp
#include <asc/std/cstdlib>
#include <asc/std/cstdint>
#include <cstdlib>
#include <new>

bool check_tile_buffer()
{
    constexpr unsigned weights = 16;
    void* storage = asc::std::aligned_alloc(weights * sizeof(float), 32);
    if (storage == nullptr) {
        return false;
    }
    struct WeightTile { float values[weights]; };
    auto* tile = ::new (storage) WeightTile{};
    tile->values[0] = 0.5f;
    tile->values[weights - 1] = 1.0f;
    const bool ready = reinterpret_cast<asc::std::uintptr_t>(storage) % 32 == 0
                       && tile->values[0] + tile->values[weights - 1] == 1.5f;
    tile->~WeightTile();
    ::std::free(storage);
    return ready;
}
```

### 拒编 · Device compilation boundary

The name is declared only on the host. Compiling this device call diagnoses the missing member.

```cpp
#include <asc/std/cstdlib>

__global__ __vector__ void device_allocation_rejected(__gm__ int* output)
{
    output[0] = asc::std::aligned_alloc(64, 32) != nullptr;
}
```

## Related APIs

- [API list for this header](asc_std_cstdlib.md)
