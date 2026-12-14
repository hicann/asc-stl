# asc::std::cref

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

Header: `<asc/std/functional>`.

`asc::std::cref` creates a reference wrapper to a const object.

Standard semantics reference: [cppreference `functional`](https://en.cppreference.com/w/cpp/header/functional).

## Function Prototype

### Prototype 1

```cpp
namespace asc::std {
template<class T> [[nodiscard]] constexpr reference_wrapper<const T> cref(const T& value) noexcept;
} // namespace asc::std
```

### Prototype 2

```cpp
namespace asc::std {
template<class T> [[nodiscard]] constexpr reference_wrapper<const T> cref(reference_wrapper<T> value) noexcept;
} // namespace asc::std
```

## Parameters

### Parameters of Prototype 1

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `T` | The type of the wrapped object; after wrapping it is accessed as const T. |

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `value` | Input | The constant lvalue object to be wrapped; returns a reference wrapper to const T, and the object's lifetime must cover the period the wrapper is used. |

### Parameters of Prototype 2

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `T` | The type of the wrapped object; after wrapping it is accessed as const T. |

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `value` | Input | An existing `reference_wrapper<T>` object; returns a constant reference wrapper to the same target. |

## Return Value

| Applicable prototype | Return type | Description |
| --- | --- | --- |
| Prototype 1 | `reference_wrapper<const T>` | Returns a callable object or a reference wrapper that stores the call target and the selected arguments. |
| Prototype 2 | `reference_wrapper<const T>` | Returns a callable object or a reference wrapper that stores the call target and the selected arguments. |

## Constraints

- Standard callable objects and member pointer forms are supported.
- The returned reference, pointer, or non-owning wrapper does not extend the lifetime of the referenced object. When using it, the caller must ensure the object is still alive; the object must not be accessed after it is destroyed or after the lifetime of its storage ends.

## Example

### SIMT programming: Borrow local calibration state

The wrapper borrows data local to the current thread. The referent lives for every use of the wrapper.

```cpp
#include <asc/std/functional>

namespace functional_cref {
CANN_ASC_STL_API int apply(int x, int y)
{
    const auto baseline = asc::std::cref(y);
    return x - baseline.get();
}
}

__global__ void apply_cref(const int* input, const int* parameter, int* output, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i < count) {
        output[i] = functional_cref::apply(input[i], parameter[i]);
    }
}
```

### SIMD programming: Scale a tile using channel parameters

Control code applies the function object or adapter to two integer parameters per channel. Eight contiguous float features share the resulting gain. Parameter magnitudes do not exceed 32767.

```cpp
#include <asc/std/functional>

namespace functional_cref {
CANN_ASC_STL_API int apply(int x, int y)
{
    const auto baseline = asc::std::cref(y);
    return x - baseline.get();
}
}
#include "c_api/asc_simd.h"

__simd_vf__ inline void scale_cref_tile(__ubuf__ float* values, float gain)
{
    unsigned n = 8;
    vector_bool active = asc_update_mask_b32(n);
    vector_float x, scaled;
    asc_loadalign(x, values);
    asc_mul_scalar(scaled, x, gain, active);
    asc_storealign(values, scaled, active);
}

__global__ __vector__ void scale_cref_channels(__gm__ float* input, __gm__ int* controls,
                                           __gm__ float* output)
{
    asc_init();
    const unsigned tile = block_idx;
    const int x = controls[2 * tile];
    const int y = controls[2 * tile + 1];
    const float gain = static_cast<float>(functional_cref::apply(x, y));
    __ubuf__ float values[8];
    asc_copy_gm2ub(values, input + 8 * tile, sizeof(values));
    asc_sync_notify(PIPE_MTE2, PIPE_V, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_V, EVENT_ID0);
    scale_cref_tile(values, gain);
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 8 * tile, values, sizeof(values));
    asc_sync();
}
```

## Related APIs

- [API list for this header](asc_std_functional.md)
