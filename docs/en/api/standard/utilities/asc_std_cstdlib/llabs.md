# asc::std::llabs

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

Include  `<asc/std/cstdlib>`. `asc::std::llabs` takes a `long long` integer and returns its absolute value as `long long`.

## Function Prototype

```cpp
namespace asc::std {
constexpr long long llabs(long long value) noexcept;
} // namespace asc::std
```

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `value` | Input | The signed integer value whose absolute value is to be taken, of type long long; the result has no valid representation when it is the minimum negative value. |

## Return Value

| Return type | Description |
| --- | --- |
| `long long` | Returns the absolute value of a signed integer of the corresponding width. |

## Constraints

Exclude the most negative `long long` value. Its absolute value exceeds the maximum of `long long`.

## Example

### SIMT · Measure jitter in 64-bit sample times

The reference clock exceeds 32 bits. Inputs are microsecond offsets within ±10000 of the reference. Output absolute errors. One thread per entry maps `[-15,0,8]` to `[15,0,8]`.

```cpp
#include <asc/std/cstdlib>
#include <asc/std/cstddef>

__global__ void timestamp_jitter(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    constexpr long long reference = 5000000000LL;
    const long long observed = reference + input[i];
    output[i] = static_cast<int>(asc::std::llabs(observed - reference));
}
```

## Related APIs

- [API list for this header](asc_std_cstdlib.md)
