# asc::sincos (UB overload)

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

Computes the sine and cosine of angles in radians element by element. Writes sine and cosine to separate output spans. The UB overload launches SIMT threads with `asc_vf_call` and evaluates `sinf / cosf`.

To use this experimental entry, put `experimental/include` before `include` on the include path.

## Function Prototype

```cpp
template<class T>
void sincos(asc::std::span<__ubuf__ T> sine,
    asc::std::span<__ubuf__ T> cosine,
    asc::std::span<__ubuf__ const T> src,
    asc::std::span<__ubuf__ asc::std::byte> work) noexcept;
```

## Parameters

| Parameter | Meaning |
| --- | --- |
| `T` | UB input element type, either `float` or native `half`. |
| `src` | Input angles in radians. |
| `sine` | Output span receiving `sin(src[i])` at index i. |
| `cosine` | Output span receiving `cos(src[i])` at index i. |
| `work` | Reserved UB byte workspace. Pass `{}` for this implementation. |

## Return Value

The UB overload returns `void` and writes the output spans. On the 950 AIV, provide equally sized inputs and outputs with 32-byte aligned starting addresses for nonempty spans. All-empty spans are a no-op. Define `asc_stl_lib_enable_device_assertions` to terminate execution on a violated precondition. Checks are off by default.

## Constraints

On the 950 AIV the UB overload evaluates elements in SIMT threads, converting native `half` inputs to `float` first. Input and output spans must refer to accessible UB storage. The sine pass writes its output before the cosine pass reads the input. Use disjoint buffers for the input and both outputs.

Device checks validate all three ranges before any write, including partial overlap.

## Example

```cpp
#include <asc/cmath>

#if defined(__NPU_ARCH__) && __NPU_ARCH__ == 3510
__aicore__ inline void apply_sincos(__ubuf__ float* dst,
    __ubuf__ float* cosine,
    __ubuf__ const float* x,
    unsigned count)
{
    asc::sincos<float>({dst, count}, {cosine, count}, {x, count}, {});
}
#endif
```

## Related interfaces

- [Header reference](asc_cmath.md)
- [Usage guide](../../../../guide/experimental/cmath.md)
- [asc::sincos](sincos.md)
