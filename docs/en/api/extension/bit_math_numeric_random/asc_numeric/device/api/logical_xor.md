# `asc::logical_xor`

## Product support

Ascend 950PR / 950DT, AIV SIMD.

## Description

Write one where exactly one input is nonzero and zero elsewhere.

Header `<asc/numeric>`. Put `experimental/include` before `include` to select the experimental interface.

## Declaration

```cpp
template <class T>
__aicore__ void logical_xor(
    asc::std::span<asc_stl_lib_simt_ubuf asc::std::uint8_t> dst, asc::std::span<asc_stl_lib_simt_ubuf const T> x, asc::std::span<asc_stl_lib_simt_ubuf const T> y, asc::std::span<asc_stl_lib_simt_ubuf asc::std::byte>) noexcept;
```

## Parameters

| Parameter | Meaning |
| --- | --- |
| `dst` | Destination view or accumulator. |
| `x` | Operands paired at corresponding positions. |
| `y` | Operands paired at corresponding positions. |
| `workspace` | Unnamed trailing UB byte view. |

## Return value

The UB overload returns `void` and writes the equally sized output. Define `asc_stl_lib_enable_device_assertions` to terminate execution on a violated precondition. Checks are off by default.

## Constraints

The UB inputs and destination must have equal lengths. The trailing byte span may be empty.

## Example

Treat nonzero inputs as validity flags and emit byte flags for the next selection stage.

Process a tile already staged in UB from the AIV control side.

```cpp
#include <asc/numeric>

#if defined(__NPU_ARCH__)
__aicore__ inline void process_tile(__ubuf__ asc::std::uint8_t* output,
    __ubuf__ const float* samples,
    __ubuf__ const float* reference,
    unsigned n)
{
    auto dst = asc::std::span(output, n);
    auto src = asc::std::span(samples, n);
    auto ref = asc::std::span(reference, n);
    asc::logical_xor(dst, src, ref, {});
}
#endif
```

## Related APIs

- [Header declaration](../../../../../../../../experimental/include/asc/__numeric/compare.h)
- [`<asc/numeric>` experimental interface](../../../../../../guide/experimental/numeric.md)
