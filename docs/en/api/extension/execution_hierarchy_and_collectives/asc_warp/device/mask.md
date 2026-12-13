# Lane masks, active threads and voting

## Product Support

Ascend 950PR and 950DT series.

## Description

A warp has up to 32 lanes. Bit i in an `asc::lane_mask` selects lane i.

`asc::warp_all`, `asc::warp_any` and `asc::warp_ballot` take a synchronous vote within one warp. Each lane executing the call casts one vote and receives the same result as the other participants. Inside an `if` branch, only lanes that take the branch participate.

## Declarations

```cpp
namespace asc {
class lane_mask {
public:
    constexpr explicit lane_mask(unsigned bits = 0) noexcept;
    constexpr unsigned value() const noexcept;
    constexpr explicit operator unsigned() const noexcept;
    static constexpr lane_mask all() noexcept;
    static constexpr lane_mask none() noexcept;
    constexpr bool operator==(lane_mask other) const noexcept;
    constexpr bool operator!=(lane_mask other) const noexcept;
    constexpr lane_mask operator~() const noexcept;
    constexpr lane_mask operator&(lane_mask other) const noexcept;
    constexpr lane_mask& operator&=(lane_mask other) noexcept;
    constexpr lane_mask operator|(lane_mask other) const noexcept;
    constexpr lane_mask& operator|=(lane_mask other) noexcept;
    constexpr lane_mask operator^(lane_mask other) const noexcept;
    constexpr lane_mask& operator^=(lane_mask other) noexcept;
    constexpr lane_mask operator<<(int amount) const noexcept;
    constexpr lane_mask& operator<<=(int amount) noexcept;
    constexpr lane_mask operator>>(int amount) const noexcept;
    constexpr lane_mask& operator>>=(int amount) noexcept;
    static lane_mask this_lane() noexcept;
    static lane_mask all_less() noexcept;
    static lane_mask all_less_equal() noexcept;
    static lane_mask all_greater() noexcept;
    static lane_mask all_greater_equal() noexcept;
    static lane_mask all_not_equal() noexcept;
};

lane_mask active_mask() noexcept;
unsigned active_count(lane_mask group) noexcept;
unsigned active_rank(lane_mask group) noexcept;

lane_mask warp_ballot(bool predicate) noexcept;
bool warp_all(bool predicate) noexcept;
bool warp_any(bool predicate) noexcept;
}  // namespace asc
```

## Parameters

`bits` initializes the mask (default 0), `other` provides the second operand and `amount` is a shift count. `group` is the mask to count or rank. `predicate` is the vote cast by this thread. The vote functions take no lane mask.

## Return Value

`value()` and explicit conversion to unsigned return the bits. `all()` selects all 32 lanes and `none()` selects none. Equality compares all bits. The operators ~, &, | and ^ implement complement, intersection, union and exclusive-or. << and >> shift toward higher and lower lanes. Compound assignments store the result and return a reference to the mask.

`this_lane()` selects the caller. `all_less()`, `all_less_equal()`, `all_greater()`, `all_greater_equal()` and `all_not_equal()` compare lane numbers to the caller’s lane, regardless of activity. `active_mask()` selects lanes at the call site. `active_count(group)` counts set bits and `active_rank(group)` counts set bits below the caller.

| Votes | warp_all | warp_any |
| --- | --- | --- |
| All true | true | true |
| Mixed | false | true |
| All false | false | false |

`warp_ballot(predicate)` returns the mask of active lanes that voted true.

## Constraints

A vote combines the boolean inputs of participating lanes. If one lane reads memory just written by another, use the appropriate memory synchronization operation.

Shift counts outside 0–31 yield an empty mask.

The 950 primitives `asc_all`, `asc_any` and `asc_ballot` take only the predicate. CUDA’s corresponding `_sync` votes also take a participation mask. Naming lanes and waiting for them at the vote remains unsupported pending hardware support. Applying a mask after a ballot only filters the result.

## Example

Pack the positions of a target label into a bitmap. In the final warp only lanes with valid input reach the vote. Launch 32 threads per block. Each block processes up to 32 elements.

```cpp
#include <asc/warp>

__global__ void PackLabels(const int* labels, unsigned* bits, unsigned n, int target)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= n) {
        return;
    }
    const auto hits = asc::warp_ballot(labels[i] == target);
    if (threadIdx.x == 0) {
        bits[blockIdx.x] = hits.value();
    }
}
```

**Expected result**　For labels {8, 3, 8, 2} and target 8, bits[0] is 0x5.

## Related APIs

- [Warp operations](../device_apis.md)

## Individual API reference

- [`active_count`](api/active_count.md)
- [`active_mask`](../active_mask.md)
- [`active_rank`](api/active_rank.md)
- [`lane_mask`](../lane_mask.md)
- [`warp_all`](../warp_all.md)
- [`warp_any`](../warp_any.md)
- [`warp_ballot`](../warp_ballot.md)
