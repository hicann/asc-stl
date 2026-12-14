# asc::std::is_eq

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

`asc::std::is_eq` evaluates `value == 0` and returns bool. It tests whether the comparison result is equivalent to zero.

Standard semantics reference: [cppreference `compare`](https://en.cppreference.com/w/cpp/header/compare).

## Function Prototype

```cpp
namespace asc::std {
constexpr bool is_eq(partial_ordering value) noexcept;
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
| `bool` | Returns `true` for `equivalent` and `false` for every other result. |

## Constraints

- `weak_ordering` and `strong_ordering` can be passed through implicit conversion. This function returns `false` for `partial_ordering::unordered`.

## Example

### SIMT programming: Match sparse feature IDs

The input holds pairs of unsigned feature IDs from two streams. One thread compares a pair and passes the strong ordering to `is_eq`. Equal IDs yield 1. Pairs `[(7,7), (7,9), (9,7)]` produce `[1,0,0]`.

Launch a one-dimensional grid with at least `count` threads and use separate input and output buffers. Threads beyond the task count return immediately.

```cpp
#include <asc/std/compare>
#include <asc/std/cstddef>

__global__ void match_sparse_ids(const unsigned* ids, unsigned char* matches, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const auto order = asc::std::compare_strong_order_fallback{}(ids[2 * i], ids[2 * i + 1]);
    matches[i] = asc::std::is_eq(order);
}
```

## Related APIs

- [API list for this header](asc_std_compare.md)
