# asc::isfinite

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

Computes the test for a finite value element by element. Each result is one byte, 1 for true and 0 for false. The UB overload launches SIMT threads with `asc_vf_call` and evaluates `isfinite`.

Both infinities and NaNs produce a zero output byte.

To use this experimental entry, put `experimental/include` before `include` on the include path.

## Function Prototype

```cpp
template<class T>
void isfinite(asc::std::span<__ubuf__ asc::std::uint8_t> dst,
    asc::std::span<__ubuf__ const T> x,
    asc::std::span<__ubuf__ asc::std::byte> work) noexcept;
```

## Parameters

| Parameter | Meaning |
| --- | --- |
| `T` | UB input element type, either `float` or native `half`. |
| `dst` | Writable UB span receiving one byte per input, one for true and zero for false. |
| `x` | Read-only UB input span. Its length is measured in elements. |
| `work` | Reserved UB byte workspace. Pass `{}` for this implementation. |

## Return Value

The UB overload returns `void` and writes the output spans. On the 950 AIV, provide equally sized inputs and outputs with 32-byte aligned starting addresses for nonempty spans. All-empty spans are a no-op. Define `asc_stl_lib_enable_device_assertions` to terminate execution on a violated precondition. Checks are off by default.

## Constraints

On the 950 AIV the UB overload evaluates elements in SIMT threads, converting native `half` inputs to `float` first. Input and output spans must refer to accessible UB storage.

## Example

```cpp
#include <asc/cmath>

#if defined(__NPU_ARCH__) && __NPU_ARCH__ == 3510
__aicore__ inline void apply_isfinite(__ubuf__ asc::std::uint8_t* dst,
    __ubuf__ const float* x,
    unsigned count)
{
    asc::isfinite<float>({dst, count}, {x, count}, {});
}
#endif
```

## Related interfaces

- [Header reference](asc_cmath.md)
- [Usage guide](../../../../guide/experimental/cmath.md)
