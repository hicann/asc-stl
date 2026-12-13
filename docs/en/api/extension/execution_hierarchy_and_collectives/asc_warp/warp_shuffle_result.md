# asc::warp_shuffle_result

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

Header: `<asc/warp>`.

`asc::warp_shuffle_result` holds both the data obtained by the warp shuffle and whether the source lane is valid.

This interface is available in AI Core SIMT programming.

## Declaration

```cpp
namespace asc {
template<class T> struct warp_shuffle_result {
    T data;
    bool valid;
};
} // namespace asc
```

## Constraints

- T can only be int, unsigned int, float, long long, or unsigned long long.

## Example

Use the validity flag to handle the right edge of each tile. Use one-dimensional blocks of 32 threads and round the block count up to cover the input.

```cpp
#include <asc/warp>

__global__ void ForwardSlope(const float* input, float* output, unsigned n)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= n) {
        return;
    }
    const float value = input[i];
    const asc::warp_shuffle_result<float> source = asc::warp_shuffle_down(value, 1, asc::active_mask());
    output[i] = source.valid ? source.data - value : 0.0f;
}
```

**Expected result**　Input {2, 5, 4} produces {3, -1, 0}.

## Related APIs

- [API list for this header](asc_warp.md)
