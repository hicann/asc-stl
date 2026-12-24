# asc::fma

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

Computes the fused multiply-add of x, y and z element by element. The UB result is written to `dst`. The UB overload launches SIMT threads with `asc_vf_call` and evaluates `fmaf`. The SIMD register overload uses `asc_fma` on lanes selected by active and returns a register value.

To use this experimental entry, put `experimental/include` before `include` on the include path.

## Function Prototype

```cpp
template<class T>
void fma(asc::std::span<__ubuf__ T> dst,
    asc::std::span<__ubuf__ const T> x,
    asc::std::span<__ubuf__ const T> y,
    asc::std::span<__ubuf__ const T> z,
    asc::std::span<__ubuf__ asc::std::byte> work) noexcept;

template<class T>
vector_value<T> fma(vector_value<T> x, vector_value<T> y, vector_value<T> z, vector_mask active) noexcept;
```

## Parameters

**UB overload**

| Parameter | Meaning |
| --- | --- |
| `T` | UB input element type, either `float` or native `half`. |
| `dst` | Writable UB span receiving the result at the corresponding index as `T`. |
| `x` | Read-only UB span providing the first factor at each index. |
| `y` | Read-only UB span providing the second factor at each index. |
| `z` | Read-only UB span providing the addend at each index. |
| `work` | Reserved UB byte workspace. Pass `{}` for this implementation. |

**SIMD register overload**

| Parameter | Meaning |
| --- | --- |
| `T` | Register lane type. Supported native types include `float`, native `half` and native `bfloat16_t`. |
| `x`, `y`, `z` | Input registers. Each active lane computes `x[i] × y[i] + z[i]`, with `z` as the addend. |
| `active` | Mask of participating lanes, built for the element width of `T`. |

## Return Value

The UB overload returns `void` and writes the output spans. On the 950 AIV, provide equally sized inputs and outputs with 32-byte aligned starting addresses for nonempty spans. All-empty spans are a no-op. Define `asc_stl_lib_enable_device_assertions` to terminate execution on a violated precondition. Checks are off by default.

The register overload returns `vector_value<T>` directly. Use the lanes selected by `active` when consuming or storing results.

## Constraints

On the 950 AIV the UB overload evaluates elements in SIMT threads, converting native `half` inputs to `float` first. Input and output spans must refer to accessible UB storage. Call the register overload from a SIMD vector function.

## Example

```cpp
#include <asc/cmath>

#if defined(__NPU_ARCH__) && __NPU_ARCH__ == 3510
__aicore__ inline void apply_fma(__ubuf__ float* dst,
    __ubuf__ const float* x,
    __ubuf__ const float* y,
    __ubuf__ const float* z,
    unsigned count)
{
    asc::fma<float>({dst, count}, {x, count}, {y, count}, {z, count}, {});
}

__simd_callee__ inline asc::vector_value<float> apply_lanes(asc::vector_value<float> x, asc::vector_value<float> y, asc::vector_value<float> z, asc::vector_mask active)
{
    return asc::fma(x, y, z, active);
}
#endif
```

## Related interfaces

- [Header reference](asc_cmath.md)
- [Usage guide](../../../../guide/experimental/cmath.md)
