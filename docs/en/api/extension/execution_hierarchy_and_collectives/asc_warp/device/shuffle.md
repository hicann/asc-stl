# Shuffle values within a warp

## Product Support

Ascend 950PR and 950DT series.

## Description

Each lane offers one value and requests a source lane in its contiguous group of Width lanes.

## Declarations

```cpp
namespace asc {
template<class T> struct warp_shuffle_result { T data; bool valid = false; };

template <int Width = warp_size>
warp_shuffle_result<float> warp_shuffle_idx(
    float value, int lane, lane_mask selected) noexcept;
template <int Width = warp_size>
warp_shuffle_result<int> warp_shuffle_idx(
    int value, int lane, lane_mask selected) noexcept;
template <int Width = warp_size>
warp_shuffle_result<unsigned int> warp_shuffle_idx(
    unsigned int value, int lane, lane_mask selected) noexcept;
template <int Width = warp_size>
warp_shuffle_result<long long> warp_shuffle_idx(
    long long value, int lane, lane_mask selected) noexcept;
template <int Width = warp_size>
warp_shuffle_result<unsigned long long> warp_shuffle_idx(
    unsigned long long value, int lane, lane_mask selected) noexcept;
template <int Width = warp_size>
warp_shuffle_result<float> warp_shuffle_up(
    float value, int lane, lane_mask selected) noexcept;
template <int Width = warp_size>
warp_shuffle_result<int> warp_shuffle_up(
    int value, int lane, lane_mask selected) noexcept;
template <int Width = warp_size>
warp_shuffle_result<unsigned int> warp_shuffle_up(
    unsigned int value, int lane, lane_mask selected) noexcept;
template <int Width = warp_size>
warp_shuffle_result<long long> warp_shuffle_up(
    long long value, int lane, lane_mask selected) noexcept;
template <int Width = warp_size>
warp_shuffle_result<unsigned long long> warp_shuffle_up(
    unsigned long long value, int lane, lane_mask selected) noexcept;
template <int Width = warp_size>
warp_shuffle_result<float> warp_shuffle_down(
    float value, int lane, lane_mask selected) noexcept;
template <int Width = warp_size>
warp_shuffle_result<int> warp_shuffle_down(
    int value, int lane, lane_mask selected) noexcept;
template <int Width = warp_size>
warp_shuffle_result<unsigned int> warp_shuffle_down(
    unsigned int value, int lane, lane_mask selected) noexcept;
template <int Width = warp_size>
warp_shuffle_result<long long> warp_shuffle_down(
    long long value, int lane, lane_mask selected) noexcept;
template <int Width = warp_size>
warp_shuffle_result<unsigned long long> warp_shuffle_down(
    unsigned long long value, int lane, lane_mask selected) noexcept;
template <int Width = warp_size>
warp_shuffle_result<float> warp_shuffle_xor(
    float value, int lane, lane_mask selected) noexcept;
template <int Width = warp_size>
warp_shuffle_result<int> warp_shuffle_xor(
    int value, int lane, lane_mask selected) noexcept;
template <int Width = warp_size>
warp_shuffle_result<unsigned int> warp_shuffle_xor(
    unsigned int value, int lane, lane_mask selected) noexcept;
template <int Width = warp_size>
warp_shuffle_result<long long> warp_shuffle_xor(
    long long value, int lane, lane_mask selected) noexcept;
template <int Width = warp_size>
warp_shuffle_result<unsigned long long> warp_shuffle_xor(
    unsigned long long value, int lane, lane_mask selected) noexcept;
}  // namespace asc
```

## Parameters

`value` is the offered value. `selected` marks participating lanes. Given group-relative lane i, the second argument k selects source k for idx, i − k for up, i + k for down and i XOR k for xor.

## Return Value

`warp_shuffle_result<T>::data` holds the source value and `valid` is true on success. If the source is inactive, either lane is unselected or the source is outside the group, data retains the caller’s input and valid is false.

## Constraints

Width is 1, 2, 4, 8, 16 or 32 (default). All callers supply the same mask. The second argument must be in [0, Width).

The native [asc_shfl](https://asc.gitcode.com/api/SIMT-API/Warp_functions/Warp_shfl_functions/asc_shfl.html) takes a source lane and width. It has no participation-mask parameter. All four shuffle functions check that the caller and source belong to `selected & active_mask()`. The CUDA/CCCL mask additionally identifies lanes that must reach the collective. This synchronization remains incomplete on 950 pending hardware support.

## Example

Compute adjacent differences within each warp-sized signal tile. The first sample in each tile has no predecessor and writes zero. Launch 32 threads per block. Each block processes up to 32 elements.

```cpp
#include <asc/warp>

__global__ void TileDifference(const float* samples, float* differences, unsigned n)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= n) {
        return;
    }
    const float value = samples[i];
    const auto previous = asc::warp_shuffle_up(value, 1, asc::active_mask());
    differences[i] = previous.valid ? value - previous.data : 0.0f;
}
```

**Expected result**　Samples {2, 5, 4, 9} produce {0, 3, -1, 5}.

## Read a reference, successor and paired channel

Use 32 threads per block and four adjacent lanes per channel group. idx broadcasts the first channel’s 64-bit record ID. down reads the successor and xor exchanges adjacent even and odd channels. Check validity for partial groups. Values [2,5,4,9] give forward differences [3,-1,5,0] and paired values [5,2,9,4].

```cpp
#include <asc/warp>

__global__ void channel_neighbors(const float* x, const unsigned long long* ids,
    float* difference, float* paired, unsigned long long* reference, unsigned n)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= n) return;
    const auto active = asc::active_mask();
    const auto leader = asc::warp_shuffle_idx<4>(ids[i], 0, active);
    const auto next = asc::warp_shuffle_down<4>(x[i], 1, active);
    const auto partner = asc::warp_shuffle_xor<4>(x[i], 1, active);
    reference[i] = leader.data;
    difference[i] = next.valid ? next.data - x[i] : 0.0f;
    paired[i] = partner.data;
}
```

## Related APIs

- [Warp operations](../device_apis.md)

## Individual API reference

- [`warp_shuffle_down`](api/warp_shuffle_down.md)
- [`warp_shuffle_idx`](api/warp_shuffle_idx.md)
- [`warp_shuffle_result`](../warp_shuffle_result.md)
- [`warp_shuffle_up`](api/warp_shuffle_up.md)
- [`warp_shuffle_xor`](api/warp_shuffle_xor.md)
