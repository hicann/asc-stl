# asc::warp_reduce_add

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

`asc::warp_reduce_add` sums `value` across all participating lanes in the current warp and returns the same reduction result to every participating lane. This interface performs the intra-warp addition reduction without going through global memory.

## Function Prototype

### Prototype 1

```cpp
namespace asc {
float warp_reduce_add(float value) noexcept;
} // namespace asc
```

### Prototype 2

```cpp
namespace asc {
int warp_reduce_add(int value) noexcept;
} // namespace asc
```

### Prototype 3

```cpp
namespace asc {
unsigned int warp_reduce_add(unsigned int value) noexcept;
} // namespace asc
```

## Parameters

### Parameters of Prototype 1

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `value` | Input | The value this lane contributes to the reduction. |

### Parameters of Prototype 2

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `value` | Input | The value this lane contributes to the reduction. |

### Parameters of Prototype 3

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `value` | Input | The value this lane contributes to the reduction. |

## Return Value

| Applicable prototype | Return type | Description |
| --- | --- | --- |
| Prototype 1 | `float` | Returns the sum of the float input values of all participating lanes. |
| Prototype 2 | `int` | Returns the sum of the int input values of all participating lanes. |
| Prototype 3 | `unsigned int` | Returns the sum of the unsigned int input values of all participating lanes. |

## Constraints

On Ascend 950 this overload reduces all lanes active at the call site and returns the result to each active thread. An explicit participation-mask parameter awaits hardware support.

- Can only be called in AI Core SIMT programming.
- All participating active threads must call it in converged control flow.

## Example

Write the sum of each warp to the partial-reduction buffer. Use one-dimensional blocks of 32 threads and round the block count up to cover the input.

```cpp
#include <asc/warp>

__global__ void SumTile(const float* input, float* partial, unsigned n)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= n) {
        return;
    }
    const float value = asc::warp_reduce_add(input[i]);
    if (threadIdx.x == 0) {
        partial[blockIdx.x] = value;
    }
}
```

**Expected result**　For {2, -1, 7}, partial[0] is 8.

## Related APIs

- [API list for this header](asc_warp.md)
