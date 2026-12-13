# asc::warp_reduce_min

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

`asc::warp_reduce_min` returns the minimum of the values of the participating lanes in the current warp.

## Function Prototype

### Prototype 1

```cpp
namespace asc {
float warp_reduce_min(float value) noexcept;
} // namespace asc
```

### Prototype 2

```cpp
namespace asc {
int warp_reduce_min(int value) noexcept;
} // namespace asc
```

### Prototype 3

```cpp
namespace asc {
unsigned int warp_reduce_min(unsigned int value) noexcept;
} // namespace asc
```

## Parameters

### Parameters of Prototype 1

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `value` | Input | The input value this lane contributes to the reduction: returns the minimum of this value across all lanes of the warp. |

### Parameters of Prototype 2

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `value` | Input | The input value this lane contributes to the reduction: returns the minimum of this value across all lanes of the warp. |

### Parameters of Prototype 3

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `value` | Input | The input value this lane contributes to the reduction: returns the minimum of this value across all lanes of the warp. |

## Return Value

| Applicable prototype | Return type | Description |
| --- | --- | --- |
| Prototype 1 | `float` | Returns the result of reducing the participating threads or the contiguous range according to the interface name. |
| Prototype 2 | `int` | Returns the result of reducing the participating threads or the contiguous range according to the interface name. |
| Prototype 3 | `unsigned int` | Returns the result of reducing the participating threads or the contiguous range according to the interface name. |

## Constraints

On Ascend 950 this overload reduces all lanes active at the call site and returns the result to each active thread. An explicit participation-mask parameter awaits hardware support.

- Can only be called in AI Core SIMT programming.
- All participating active threads must call it in converged control flow.

## Example

Write the minimum of each warp to the partial-reduction buffer. Use one-dimensional blocks of 32 threads and round the block count up to cover the input.

```cpp
#include <asc/warp>

__global__ void TileMinimum(const float* input, float* partial, unsigned n)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= n) {
        return;
    }
    const float value = asc::warp_reduce_min(input[i]);
    if (threadIdx.x == 0) {
        partial[blockIdx.x] = value;
    }
}
```

**Expected result**　For {2, -1, 7}, partial[0] is -1.

## Related APIs

- [API list for this header](asc_warp.md)
