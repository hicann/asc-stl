# asc::std::is_neq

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

Header: `<asc/std/compare>`.

`asc::std::is_neq` evaluates `value != 0` and returns bool. It tests whether the comparison result is different from zero.

Standard semantics reference: [cppreference `compare`](https://en.cppreference.com/w/cpp/header/compare).

## Function Prototype

```cpp
namespace asc::std {
constexpr bool is_neq(partial_ordering value) noexcept;
} // namespace asc::std
```

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `value` | Input | The `partial_ordering` result to test, such as `partial_ordering::less`. |

## Return Value

| Return type | Description |
| --- | --- |
| `bool` | Returns `true` for `less`, `greater`, `unordered` and `false` for every other result. |

## Constraints

- `weak_ordering` and `strong_ordering` can be passed through implicit conversion. This function returns `true` for `partial_ordering::unordered`.

## Example

### SIMT programming: Flag unequal or missing sample pairs

A thread compares an old sample and its replacement, stored adjacently. Equal samples allow reuse of the previous result. All other pairs, including unordered pairs containing NaN, are marked 1 for reprocessing. Input `[(1,1), (1,2), (NaN,NaN), (-0,+0)]` gives `[0,1,1,0]`.

Launch a one-dimensional grid with at least `count` threads and use separate input and output buffers. Threads beyond the task count return immediately.

```cpp
#include <asc/std/compare>
#include <asc/std/cstddef>

__global__ void flag_changed_samples(const float* samples, unsigned char* changed, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const auto order = asc::std::compare_partial_order_fallback{}(samples[2 * i], samples[2 * i + 1]);
    changed[i] = asc::std::is_neq(order);
}
```

## Related APIs

- [API list for this header](asc_std_compare.md)
