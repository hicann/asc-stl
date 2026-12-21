# asc::std::labs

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

Include  `<asc/std/cstdlib>`. `asc::std::labs` takes a `long` integer and returns its absolute value as `long`.

## Function Prototype

```cpp
namespace asc::std {
constexpr long labs(long value) noexcept;
} // namespace asc::std
```

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `value` | Input | The signed integer value whose absolute value is to be taken, of type long; the result has no valid representation when it is the minimum negative value. |

## Return Value

| Return type | Description |
| --- | --- |
| `long` | Returns the absolute value of a signed integer of the corresponding width. |

## Constraints

The integer magnitude must fit in the original type. Assertions diagnose the minimum signed value.

## Example

### SIMT · Measure the distance to an anchor row

Sample row indices range from 0 to 65535. The anchor is row 12. Form a signed difference to include positions on either side. One thread per entry maps `[0,11,12,30]` to `[12,1,0,18]`.

```cpp
#include <asc/std/cstdlib>
#include <asc/std/cstddef>

__global__ void distance_to_anchor(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const long distance = asc::std::labs(static_cast<long>(input[i]) - 12L);
    output[i] = static_cast<int>(distance);
}
```

## Related APIs

- [API list for this header](asc_std_cstdlib.md)
