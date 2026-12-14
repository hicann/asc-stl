# asc::std::launder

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

Header: `<asc/std/new>`. Including only `<asc/std/memory>` does not provide this function.

`asc::std::launder` obtains a pointer usable for accessing the new object after an object lifetime transition.

Standard semantics reference: [cppreference `launder`](https://en.cppreference.com/w/cpp/utility/launder).

## Function Prototype

```cpp
namespace asc::std {
template<class T> constexpr T* launder(T* pointer) noexcept;
}
```

This single template has been provided since C++17 and can be used in the corresponding pointer domains of Host, AI Core SIMD programming, and AI Core SIMT programming.

## Parameters

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `T` | Pointed-to object type, optionally `const` or `volatile`. |

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `pointer` | Input | A `T*` to the address of a live object of type `T`, allowing different `const` or `volatile` qualifiers. |

## Return Value

| Return type | Description |
| --- | --- |
| `T*` | A pointer to the currently live object at the same storage address. |

## Constraints

- Before the call, a type-compatible live object must already exist at the given address and the storage reachability conditions must hold; this function allocates no storage and starts no object lifetime.
- The returned pointer's usable period is limited by the lifetimes of the current object and the underlying storage; after destroying the object it must not be used for access again.
- The header and the pointer's execution location and address space must match; this call performs no GM/UB address-space conversion.

T must be an object type and may be const or volatile. The address must hold a live object of a similar type. Null, void and function pointers are unsuitable, and the result cannot provide access to bytes unreachable through the argument.

## Example

### SIMD programming: Refresh quantization metadata in place

End the old coefficient record’s lifetime, construct its replacement in the same storage, and use launder on saved pointers. The recovered pointers preserve their cv qualification. Input [2,9,11,3] gives [9,3].

Store each pair of input integers consecutively and reserve one output integer per tile. The two buffers are separate and start on 32-byte boundaries. Each vector core loads up to eight pairs into UB in one transfer and stores the results together. Launch two cores for 11 tiles. They process eight and three pairs respectively, and the last core writes only three results.

```cpp
#include <asc/std/new>
#include "c_api/asc_simd.h"
#include <asc/std/type_traits>

namespace launder_tiles_simd_detail {
struct Coefficient { const int value; };

__aicore__ int process(int a, int b)
{
    alignas(Coefficient) unsigned char bytes[sizeof(Coefficient)];
    auto* previous = ::new (static_cast<void*>(bytes)) Coefficient{a};
    const Coefficient* read_only = previous;
    volatile Coefficient* observed = previous;
    const volatile Coefficient* inspected = previous;
    previous->~Coefficient();
    auto* current = ::new (static_cast<void*>(bytes)) Coefficient{b};
    static_assert(asc::std::is_same_v<decltype(asc::std::launder(read_only)), const Coefficient*>);
    const bool same = asc::std::launder(previous) == current &&
                      asc::std::launder(observed) == current && asc::std::launder(inspected) == current;
    const int result = same ? asc::std::launder(read_only)->value : 0;
    current->~Coefficient();
    return result;
}
}

__global__ __vector__ void launder_tiles_simd(__gm__ int* input, __gm__ int* output, unsigned tiles)
{
    asc_init();
    const unsigned first = 8 * block_idx;
    if (first >= tiles) { return; }
    const unsigned count = tiles - first < 8 ? tiles - first : 8;
    __ubuf__ int pairs[16];
    __ubuf__ int results[8];
    asc_copy_gm2ub_align(pairs, input + 2 * first, 2 * count * sizeof(int));
    asc_sync_notify(PIPE_MTE2, PIPE_S, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_S, EVENT_ID0);

    for (unsigned i = 0; i < count; ++i) {
        results[i] = launder_tiles_simd_detail::process(pairs[2 * i], pairs[2 * i + 1]);
    }
    asc_sync_notify(PIPE_S, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_S, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm_align(output + first, results, count * sizeof(int));
    asc_sync();
}
```

### SIMT programming: Refresh quantization metadata in place

End the old coefficient record’s lifetime, construct its replacement in the same storage, and use launder on saved pointers. The recovered pointers preserve their cv qualification. Input [2,9,11,3] gives [9,3].

Each SIMT thread handles one tile. Launch a grid covering tiles entries. Each tile consumes two adjacent integers. Local records belong to that invocation. Pass tiles = 0 for an empty batch.

```cpp
#include <asc/std/new>
#include <asc/std/type_traits>
#include "simt_api/asc_simt.h"

namespace launder_tiles_simt_detail {
struct Coefficient { const int value; };

CANN_ASC_STL_SIMT_API int process(int a, int b)
{
    alignas(Coefficient) unsigned char bytes[sizeof(Coefficient)];
    auto* previous = ::new (static_cast<void*>(bytes)) Coefficient{a};
    const Coefficient* read_only = previous;
    volatile Coefficient* observed = previous;
    const volatile Coefficient* inspected = previous;
    previous->~Coefficient();
    auto* current = ::new (static_cast<void*>(bytes)) Coefficient{b};
    static_assert(asc::std::is_same_v<decltype(asc::std::launder(read_only)), const Coefficient*>);
    const bool same = asc::std::launder(previous) == current &&
                      asc::std::launder(observed) == current && asc::std::launder(inspected) == current;
    const int result = same ? asc::std::launder(read_only)->value : 0;
    current->~Coefficient();
    return result;
}
}

__global__ void launder_tiles_simt(const int* input, int* output, unsigned tiles)
{
    const unsigned tile = blockIdx.x * blockDim.x + threadIdx.x;
    if (tile < tiles) {
        output[tile] = launder_tiles_simt_detail::process(input[2 * tile], input[2 * tile + 1]);
    }
}
```

## Related APIs

- [API list for this header](asc_std_new.md)
