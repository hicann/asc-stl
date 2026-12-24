# asc::sqrt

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

Computes the square root element by element. The UB result is written to `dst`. The UB overload launches SIMT threads with `asc_vf_call` and evaluates `sqrtf`. The SIMD register overload uses `asc_sqrt` on lanes selected by active and returns a register value.

Returns the nonnegative root for nonnegative inputs. An input of 9.0f gives 3.0f.

To use this experimental entry, put `experimental/include` before `include` on the include path.

## Function Prototype

```cpp
template<class T>
void sqrt(asc::std::span<__ubuf__ T> dst,
    asc::std::span<__ubuf__ const T> x,
    asc::std::span<__ubuf__ asc::std::byte> work) noexcept;

template<class T>
vector_value<T> sqrt(vector_value<T> input, vector_mask active) noexcept;
```

## Parameters

**UB overload**

| Parameter | Meaning |
| --- | --- |
| `T` | UB input element type, either `float` or native `half`. |
| `dst` | Writable UB span receiving the result at the corresponding index as `T`. |
| `x` | Read-only UB input span. Its length is measured in elements. |
| `work` | Reserved UB byte workspace. Pass `{}` for this implementation. |

**SIMD register overload**

| Parameter | Meaning |
| --- | --- |
| `T` | Register lane type. Supported native types include `float` and native `half`. |
| `input` | Input register providing one operand per active lane. |
| `active` | Mask of participating lanes, built for the element width of `T`. |

## Return Value

The UB overload returns `void` and writes the output spans. On the 950 AIV, provide equally sized inputs and outputs with 32-byte aligned starting addresses for nonempty spans. All-empty spans are a no-op. Define `asc_stl_lib_enable_device_assertions` to terminate execution on a violated precondition. Checks are off by default.

Negative inputs are still handled by `sqrtf`.

The register overload returns `vector_value<T>` directly. Use the lanes selected by `active` when consuming or storing results.

## Constraints

On the 950 AIV the UB overload evaluates elements in SIMT threads, converting native `half` inputs to `float` first. Input and output spans must refer to accessible UB storage. Call the register overload from a SIMD vector function.

## Example

```cpp
#include <asc/cmath>

#if defined(__NPU_ARCH__) && __NPU_ARCH__ == 3510
__aicore__ inline void apply_sqrt(__ubuf__ float* dst,
    __ubuf__ const float* x,
    unsigned count)
{
    asc::sqrt<float>({dst, count}, {x, count}, {});
}

__simd_callee__ inline asc::vector_value<float> apply_lanes(asc::vector_value<float> x, asc::vector_mask active)
{
    return asc::sqrt(x, active);
}
#endif
```

## Related interfaces

- [Header reference](asc_cmath.md)
- [Usage guide](../../../../guide/experimental/cmath.md)
