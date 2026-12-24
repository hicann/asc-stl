# `asc::greater_equal`

## Product support

Ascend 950PR / 950DT, AIV SIMD.

## Description

Test x >= y at each position.

Header `<asc/numeric>`. Put `experimental/include` before `include` to select the experimental interface.

## Declaration

```cpp
template <class T>
__simd_callee__ vector_mask greater_equal(vector_value<T> x, vector_value<T> y, vector_mask active) noexcept;

template <class T>
__aicore__ void greater_equal(
    asc::std::span<asc_stl_lib_simt_ubuf asc::std::uint8_t> dst, asc::std::span<asc_stl_lib_simt_ubuf const T> x, asc::std::span<asc_stl_lib_simt_ubuf const T> y, asc::std::span<asc_stl_lib_simt_ubuf asc::std::byte>) noexcept;
```

## Parameters

| Parameter | Meaning |
| --- | --- |
| `x` | Operands paired at corresponding positions. |
| `y` | Operands paired at corresponding positions. |
| `active` | Mask selecting participating lanes at the input element width. |
| `dst` | Destination view or accumulator. |
| `workspace` | Unnamed trailing UB byte view. |

## Return value

Return a per-lane predicate mask.

The UB overload returns `void` and writes the equally sized output. Define `asc_stl_lib_enable_device_assertions` to terminate execution on a violated precondition. Checks are off by default.

## Constraints

The UB inputs and destination must have equal lengths. The trailing byte span may be empty.

## Example

Compare each channel sample with its reference and produce flags for a subsequent filtering stage.

### VF

Process 1 to 64 consecutive elements in a VF, masking the tail with active.

```cpp
#include <asc/numeric>

#if defined(__NPU_ARCH__)
__simd_vf__ inline void process_tile(__ubuf__ unsigned* output,
    __ubuf__ const float* x_tile,
    __ubuf__ const float* y_tile,
    unsigned n)
{
    const auto active = asc::first_n_mask<float>(n);
    const auto x = asc::load_vector(asc::std::span<asc_stl_lib_simt_ubuf const float>(x_tile, n), 0, 1, active);
    const auto y = asc::load_vector(asc::std::span<asc_stl_lib_simt_ubuf const float>(y_tile, n), 0, 1, active);
    const auto result = asc::greater_equal(x, y, active);
    const auto flags = asc::iota_values(1u, 0u, result);
    asc::store_vector(asc::std::span<asc_stl_lib_simt_ubuf unsigned>(output, n), 0, 1, flags, active);
}
#endif
```

### UB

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
    asc::greater_equal(dst, src, ref, {});
}
#endif
```

## Related APIs

- [Header declaration](../../../../../../../../experimental/include/asc/__numeric/compare.h)
- [`<asc/numeric>` experimental interface](../../../../../../guide/experimental/numeric.md)
