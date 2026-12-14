# asc::std::is_lteq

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

`asc::std::is_lteq` evaluates `value <= 0` and returns bool. It tests whether the comparison result is less than or equivalent to zero.

Standard semantics reference: [cppreference `compare`](https://en.cppreference.com/w/cpp/header/compare).

## Function Prototype

```cpp
namespace asc::std {
constexpr bool is_lteq(partial_ordering value) noexcept;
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
| `bool` | Returns `true` for `less`, `equivalent` and `false` for every other result. |

## Constraints

- `weak_ordering` and `strong_ordering` can be passed through implicit conversion. This function returns `false` for `partial_ordering::unordered`.

## Example

### SIMT programming: Select neighbors within a radius

The input holds nonnegative squared distances to a center point. Each thread checks one point and includes the boundary where squared distance equals squared radius. NaN is excluded. With squared radius 4, input `[1,4,9,NaN]` gives `[1,1,0,0]`.

Launch a one-dimensional grid with at least `count` threads and use separate input and output buffers. Threads beyond the task count return immediately.

```cpp
#include <asc/std/compare>
#include <asc/std/cstddef>

__global__ void inside_radius(const float* squared_distances, unsigned char* neighbors, unsigned count, float radius_squared)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const auto order = asc::std::compare_partial_order_fallback{}(squared_distances[i], radius_squared);
    neighbors[i] = asc::std::is_lteq(order);
}
```

## Related APIs

- [API list for this header](asc_std_compare.md)
