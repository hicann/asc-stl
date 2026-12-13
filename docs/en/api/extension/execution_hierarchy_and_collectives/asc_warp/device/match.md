# Warp matching and reductions

## Product Support

Ascend 950PR and 950DT series.

## Description

Match lane values or reduce the values provided by active lanes.

## Declarations

```cpp
namespace asc {
lane_mask warp_match_any(bool value, lane_mask selected) noexcept;
bool warp_match_all(bool value, lane_mask selected) noexcept;
lane_mask warp_match_any(float value, lane_mask selected) noexcept;
bool warp_match_all(float value, lane_mask selected) noexcept;
lane_mask warp_match_any(int value, lane_mask selected) noexcept;
bool warp_match_all(int value, lane_mask selected) noexcept;
lane_mask warp_match_any(unsigned int value, lane_mask selected) noexcept;
bool warp_match_all(unsigned int value, lane_mask selected) noexcept;
lane_mask warp_match_any(long long value, lane_mask selected) noexcept;
bool warp_match_all(long long value, lane_mask selected) noexcept;
lane_mask warp_match_any(unsigned long long value, lane_mask selected) noexcept;
bool warp_match_all(unsigned long long value, lane_mask selected) noexcept;
float warp_reduce_add(float value) noexcept;
int warp_reduce_add(int value) noexcept;
unsigned int warp_reduce_add(unsigned int value) noexcept;
float warp_reduce_min(float value) noexcept;
int warp_reduce_min(int value) noexcept;
unsigned int warp_reduce_min(unsigned int value) noexcept;
float warp_reduce_max(float value) noexcept;
int warp_reduce_max(int value) noexcept;
unsigned int warp_reduce_max(unsigned int value) noexcept;
}  // namespace asc
```

## Parameters

`value` is this lane’s input. In matching operations, `selected` marks the lanes to compare.

## Return Value

`warp_match_any` returns the selected active lanes matching this lane, or an empty mask if the caller is unselected. `warp_match_all` is true only for a selected caller when the mask is nonempty and every selected lane is active and matches. `warp_reduce_add`, `warp_reduce_min` and `warp_reduce_max` return the sum, minimum and maximum of all active lanes respectively. Each caller receives the same result, of the input type.

## Constraints

Float matching compares bits, so positive and negative zero differ. Min/max ignore NaNs unless all inputs are NaN. Min prefers negative zero and max prefers positive zero.

All callers supply the same `selected`. The underlying `asc_shfl` has no participation mask. Matching compares selected active lanes; `warp_match_all` returns false if any selected lane is absent. The three reductions include all current active lanes and return the result to each. CUDA’s integer `__reduce_*_sync` takes a participation mask, while CUB WarpReduce guarantees the result only in the first lane.

## Example

For each label, write its frequency within the current warp. Launch 32 threads per block. Each block processes up to 32 elements.

```cpp
#include <asc/warp>

__global__ void LabelFrequency(const unsigned* labels, unsigned* counts, unsigned n)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= n) {
        return;
    }
    const auto peers = asc::warp_match_any(labels[i], asc::active_mask());
    counts[i] = asc::active_count(peers);
}
```

**Expected result**　Labels {7, 2, 7, 7} produce {3, 1, 3, 3}.

## Related APIs

- [Warp operations](../device_apis.md)

## Individual API reference

- [`warp_match_all`](api/warp_match_all.md)
- [`warp_match_any`](api/warp_match_any.md)
- [`warp_reduce_add`](../warp_reduce_add.md)
- [`warp_reduce_max`](../warp_reduce_max.md)
- [`warp_reduce_min`](../warp_reduce_min.md)
