# asc::warp_match_all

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

`asc::warp_match_all` determines whether the values provided by the participating lanes are all equal.

## Function Prototype

### Prototype 1

```cpp
namespace asc {
bool warp_match_all(bool value, asc::lane_mask participants = asc::lane_mask::all()) noexcept;
} // namespace asc
```

### Prototype 2

```cpp
namespace asc {
bool warp_match_all(float value, asc::lane_mask participants = asc::lane_mask::all()) noexcept;
} // namespace asc
```

### Prototype 3

```cpp
namespace asc {
bool warp_match_all(int value, asc::lane_mask participants = asc::lane_mask::all()) noexcept;
} // namespace asc
```

### Prototype 4

```cpp
namespace asc {
bool warp_match_all(long long value, asc::lane_mask participants = asc::lane_mask::all()) noexcept;
} // namespace asc
```

### Prototype 5

```cpp
namespace asc {
bool warp_match_all(unsigned int value, asc::lane_mask participants = asc::lane_mask::all()) noexcept;
} // namespace asc
```

### Prototype 6

```cpp
namespace asc {
bool warp_match_all(unsigned long long value, asc::lane_mask participants = asc::lane_mask::all()) noexcept;
} // namespace asc
```

## Parameters

### Parameters of Prototype 1

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `value` | Input | The input value this lane contributes to the match: returns true when this value is bitwise equal across all lanes in participants. |
| `participants` | Input | Lane set mask for the match (lane_mask, bit i corresponds to lane i, default lane_mask::all()): only lanes in the set participate in the comparison. |

### Parameters of Prototype 2

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `value` | Input | The input value this lane contributes to the match: returns true when this value is bitwise equal across all lanes in participants. |
| `participants` | Input | Lane set mask for the match (lane_mask, bit i corresponds to lane i, default lane_mask::all()): only lanes in the set participate in the comparison. |

### Parameters of Prototype 3

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `value` | Input | The input value this lane contributes to the match: returns true when this value is bitwise equal across all lanes in participants. |
| `participants` | Input | Lane set mask for the match (lane_mask, bit i corresponds to lane i, default lane_mask::all()): only lanes in the set participate in the comparison. |

### Parameters of Prototype 4

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `value` | Input | The input value this lane contributes to the match: returns true when this value is bitwise equal across all lanes in participants. |
| `participants` | Input | Lane set mask for the match (lane_mask, bit i corresponds to lane i, default lane_mask::all()): only lanes in the set participate in the comparison. |

### Parameters of Prototype 5

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `value` | Input | The input value this lane contributes to the match: returns true when this value is bitwise equal across all lanes in participants. |
| `participants` | Input | Lane set mask for the match (lane_mask, bit i corresponds to lane i, default lane_mask::all()): only lanes in the set participate in the comparison. |

### Parameters of Prototype 6

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `value` | Input | The input value this lane contributes to the match: returns true when this value is bitwise equal across all lanes in participants. |
| `participants` | Input | Lane set mask for the match (lane_mask, bit i corresponds to lane i, default lane_mask::all()): only lanes in the set participate in the comparison. |

## Return Value

| Applicable prototype | Return type | Description |
| --- | --- | --- |
| Prototype 1 | `bool` | Returns `true` when the condition holds, otherwise `false`. |
| Prototype 2 | `bool` | Returns `true` when the condition holds, otherwise `false`. |
| Prototype 3 | `bool` | Returns `true` when the condition holds, otherwise `false`. |
| Prototype 4 | `bool` | Returns `true` when the condition holds, otherwise `false`. |
| Prototype 5 | `bool` | Returns `true` when the condition holds, otherwise `false`. |
| Prototype 6 | `bool` | Returns `true` when the condition holds, otherwise `false`. |

## Constraints

- Can only be called in AI Core SIMT programming.
- All participating active threads must call it in converged control flow.
- float keys are matched bit by bit by their object representation.

## Example

Check whether a tile of labels can be represented by a single label. Use one-dimensional blocks of 32 threads and round the block count up to cover the input.

```cpp
#include <asc/warp>

__global__ void MarkUniformLabels(const unsigned* labels, unsigned* uniform, unsigned n)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= n) {
        return;
    }
    const bool same = asc::warp_match_all(labels[i], asc::active_mask());
    if (threadIdx.x == 0) {
        uniform[blockIdx.x] = same;
    }
}
```

**Expected result**　Labels {4, 4, 4} produce uniform[0] = 1.

## Related APIs

- [`asc::lane_mask`](lane_mask.md): A bit set of lanes in a warp; bit i corresponds to the lane numbered i.
