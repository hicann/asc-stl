# asc::std::bind_front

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

`asc::std::bind_front` fixes call arguments at the front of the function object's argument list.

Standard semantics reference: [cppreference `functional`](https://en.cppreference.com/w/cpp/header/functional).

## Function Prototype

```cpp
namespace asc::std {
template<class Fn, class ...Args> constexpr auto bind_front(Fn&& function, Args&&... args) noexcept(is_nothrow_constructible_v<tuple<decay_t<Fn>, decay_t<Args>...>, Fn&&, Args&&...>);
} // namespace asc::std
```

## Parameters

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `Fn` | The type of the function, function pointer, member pointer, or function object to be invoked. |
| `Args` | The list of argument types passed to the constructor or the callable object. |

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `function` | Input/Output | A reference to the object used by "fix call arguments at the front of the function object's argument list"; the referenced object must remain valid for the duration of the call. |
| `args` | Input/Output | The list of arguments forwarded to object construction or the function call. |

## Return Value

| Return type | Description |
| --- | --- |
| `auto` | Returns a callable object or a reference wrapper that stores the call target and the selected arguments. |

## Constraints

- Standard callable objects and member pointer forms are supported.
- The wrapper stores the callable and bound arguments using their decayed types. Even with no bound arguments, `noexcept` depends on whether constructing the stored callable can throw.

## Example

### SIMT programming: Bind the channel calibration parameter

Bind the channel bias to an addition and supply the sample at invocation time.

```cpp
#include <asc/std/functional>

namespace functional_bind_front {
CANN_ASC_STL_API int apply(int x, int y)
{
    auto add_bias = asc::std::bind_front(asc::std::plus<int>{}, y);
    return add_bias(x);
}
}

__global__ void apply_bind_front(const int* input, const int* parameter, int* output, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i < count) {
        output[i] = functional_bind_front::apply(input[i], parameter[i]);
    }
}
```

### SIMD programming: Scale a tile using channel parameters

Control code applies the function object or adapter to two integer parameters per channel. Eight contiguous float features share the resulting gain. Parameter magnitudes do not exceed 32767.

```cpp
#include <asc/std/functional>

namespace functional_bind_front {
CANN_ASC_STL_API int apply(int x, int y)
{
    auto add_bias = asc::std::bind_front(asc::std::plus<int>{}, y);
    return add_bias(x);
}
}
#include "c_api/asc_simd.h"

__simd_vf__ inline void scale_bind_front_tile(__ubuf__ float* values, float gain)
{
    unsigned n = 8;
    vector_bool active = asc_update_mask_b32(n);
    vector_float x, scaled;
    asc_loadalign(x, values);
    asc_mul_scalar(scaled, x, gain, active);
    asc_storealign(values, scaled, active);
}

__global__ __vector__ void scale_bind_front_channels(__gm__ float* input, __gm__ int* controls,
                                           __gm__ float* output)
{
    asc_init();
    const unsigned tile = block_idx;
    const int x = controls[2 * tile];
    const int y = controls[2 * tile + 1];
    const float gain = static_cast<float>(functional_bind_front::apply(x, y));
    __ubuf__ float values[8];
    asc_copy_gm2ub(values, input + 8 * tile, sizeof(values));
    asc_sync_notify(PIPE_MTE2, PIPE_V, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_V, EVENT_ID0);
    scale_bind_front_tile(values, gain);
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 8 * tile, values, sizeof(values));
    asc_sync();
}
```

## Related APIs

- [API list for this header](asc_std_functional.md)
