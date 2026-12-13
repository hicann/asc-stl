# asc::warp_match_any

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

`asc::warp_match_any` returns the mask of participating lanes whose values equal the current lane's value.

## Function Prototype

### Prototype 1

```cpp
namespace asc {
asc::lane_mask warp_match_any(bool value, asc::lane_mask participants = asc::lane_mask::all()) noexcept;
} // namespace asc
```

### Prototype 2

```cpp
namespace asc {
asc::lane_mask warp_match_any(float value, asc::lane_mask participants = asc::lane_mask::all()) noexcept;
} // namespace asc
```

### Prototype 3

```cpp
namespace asc {
asc::lane_mask warp_match_any(int value, asc::lane_mask participants = asc::lane_mask::all()) noexcept;
} // namespace asc
```

### Prototype 4

```cpp
namespace asc {
asc::lane_mask warp_match_any(long long value, asc::lane_mask participants = asc::lane_mask::all()) noexcept;
} // namespace asc
```

### Prototype 5

```cpp
namespace asc {
asc::lane_mask warp_match_any(unsigned int value, asc::lane_mask participants = asc::lane_mask::all()) noexcept;
} // namespace asc
```

### Prototype 6

```cpp
namespace asc {
asc::lane_mask warp_match_any(unsigned long long value, asc::lane_mask participants = asc::lane_mask::all()) noexcept;
} // namespace asc
```

## Parameters

### Parameters of Prototype 1

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `value` | Input | The input value this lane contributes to the match: the lanes set in the returned mask have this value bitwise equal to the current lane's. |
| `participants` | Input | Lane set mask for the match (lane_mask, bit i corresponds to lane i, default lane_mask::all()): only lanes in the set participate in the comparison. |

### Parameters of Prototype 2

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `value` | Input | The input value this lane contributes to the match: the lanes set in the returned mask have this value bitwise equal to the current lane's. |
| `participants` | Input | Lane set mask for the match (lane_mask, bit i corresponds to lane i, default lane_mask::all()): only lanes in the set participate in the comparison. |

### Parameters of Prototype 3

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `value` | Input | The input value this lane contributes to the match: the lanes set in the returned mask have this value bitwise equal to the current lane's. |
| `participants` | Input | Lane set mask for the match (lane_mask, bit i corresponds to lane i, default lane_mask::all()): only lanes in the set participate in the comparison. |

### Parameters of Prototype 4

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `value` | Input | The input value this lane contributes to the match: the lanes set in the returned mask have this value bitwise equal to the current lane's. |
| `participants` | Input | Lane set mask for the match (lane_mask, bit i corresponds to lane i, default lane_mask::all()): only lanes in the set participate in the comparison. |

### Parameters of Prototype 5

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `value` | Input | The input value this lane contributes to the match: the lanes set in the returned mask have this value bitwise equal to the current lane's. |
| `participants` | Input | Lane set mask for the match (lane_mask, bit i corresponds to lane i, default lane_mask::all()): only lanes in the set participate in the comparison. |

### Parameters of Prototype 6

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `value` | Input | The input value this lane contributes to the match: the lanes set in the returned mask have this value bitwise equal to the current lane's. |
| `participants` | Input | Lane set mask for the match (lane_mask, bit i corresponds to lane i, default lane_mask::all()): only lanes in the set participate in the comparison. |

## Return Value

| Applicable prototype | Return type | Description |
| --- | --- | --- |
| Prototype 1 | `asc::lane_mask` | Returns the mask of participating lanes whose values equal the current lane's value. |
| Prototype 2 | `asc::lane_mask` | Returns the mask of participating lanes whose values equal the current lane's value. |
| Prototype 3 | `asc::lane_mask` | Returns the mask of participating lanes whose values equal the current lane's value. |
| Prototype 4 | `asc::lane_mask` | Returns the mask of participating lanes whose values equal the current lane's value. |
| Prototype 5 | `asc::lane_mask` | Returns the mask of participating lanes whose values equal the current lane's value. |
| Prototype 6 | `asc::lane_mask` | Returns the mask of participating lanes whose values equal the current lane's value. |

## Constraints

- Can only be called in AI Core SIMT programming.
- All participating active threads must call it in converged control flow.
- float keys are matched bit by bit by their object representation.

## Example

Write the positions of equal labels in each tile. Use one-dimensional blocks of 32 threads and round the block count up to cover the input.

```cpp
#include <asc/warp>

__global__ void FindEqualLabels(const unsigned* labels, unsigned* peers, unsigned n)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= n) {
        return;
    }
    peers[i] = asc::warp_match_any(labels[i], asc::active_mask()).value();
}
```

**Expected result**　Labels {8, 2, 8} produce {5, 2, 5}.

## Related APIs

- [`asc::lane_mask`](lane_mask.md): A bit set of lanes in a warp; bit i corresponds to the lane numbered i.
