# ::operator new[]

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

Header: `<asc/std/new>`.

The global array placement `operator new[]` uses the storage address provided by the caller; the interface does not allocate memory.

Standard semantics reference: [cppreference `new`](https://en.cppreference.com/w/cpp/header/new).

## Function Prototype

```cpp
void* operator new[](__SIZE_TYPE__, void* ptr) noexcept;
```

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| Unnamed `size_t` | Input | Requested size of the array in bytes. The function returns the supplied address without allocating this many bytes. |
| `ptr` | Input | A `void*` pointing to caller-provided storage, large enough for the array and aligned for its type. |

## Return Value

| Return type | Description |
| --- | --- |
| `void*` | Returns the placement storage address provided by the caller. |

## Constraints

- This overload is available on Host and in AI Core SIMD and SIMT. `ptr` must point to sufficiently sized and aligned storage.

Supply enough bytes for all elements. A placement new[] expression initializes the elements. For elements with nontrivial destructors, destroy them in reverse construction order before releasing the backing storage. A zero-length array still requires a valid storage address and has no elements to access.

## Example

The kernel writes 6 integers to `out` in global memory. The caller provides aligned storage for three ints. A direct call to operator new[] returns its address. An array placement new expression then initializes the three elements to −1, 0 and 4. Finally a zero-length array is constructed in the same storage and only its pointer is compared. Expected output: `[1, 1, -1, 0, 4, 1]`.

```cpp
#include <asc/std/new>

extern "C" __global__ __vector__ void example_new_operator_new_array(__gm__ int* out)
{
    alignas(int) unsigned char storage[3 * sizeof(int)];
    void* address = static_cast<void*>(storage);
    void* returned = ::operator new[](sizeof(storage), address);
    out[0] = returned == address;
    int* values = ::new (returned) int[3]{-1, 0, 4};
    out[1] = static_cast<void*>(values) == address;
    out[2] = values[0];
    out[3] = values[1];
    out[4] = values[2];
    int* empty = ::new (address) int[0];
    out[5] = static_cast<void*>(empty) == address;
}
```

## Related APIs

- [API list for this header](asc_std_new.md)
