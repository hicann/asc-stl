# asc::std::clamp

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

Header: `<asc/std/algorithm>`.

`asc::std::clamp` confines `value` to the closed range determined by `lower` and `upper`, available since C++17. It returns `lower` when `value` is before the lower bound, `upper` when `value` is after the upper bound, and `value` otherwise; when a custom ordering is needed, the comparison rule can be specified through the `compare` parameter.

Standard semantics reference: [cppreference `algorithm`](https://en.cppreference.com/w/cpp/header/algorithm).

## Function Prototype

### Prototype 1

```cpp
namespace asc::std {
template<class T, class Compare> [[nodiscard]] constexpr const T& clamp(const T& value, const T& lower, const T& upper, Compare compare);
} // namespace asc::std
```

### Prototype 2

```cpp
namespace asc::std {
template<class T> [[nodiscard]] constexpr const T& clamp(const T& value, const T& lower, const T& upper);
} // namespace asc::std
```

## Parameters

### Parameters of Prototype 1

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `T` | Type of value, lower, and upper; the three parameters must be comparable under the selected comparison rule. |
| `Compare` | Type of the custom comparison object; this object determines whether the first argument is ordered before the second. |

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `value` | Input | The value to be confined to the specified range. |
| `lower` | Input | Lower bound of the range. |
| `upper` | Input | Upper bound of the range. |
| `compare` | Input | Custom comparison object; compare(left, right) returning true means left is ordered before right. |

### Parameters of Prototype 2

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `T` | Type of value, lower, and upper; the three parameters must be comparable under the selected comparison rule. |

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `value` | Input | The value to be confined to the specified range. |
| `lower` | Input | Lower bound of the range. |
| `upper` | Input | Upper bound of the range. |

## Return Value

| Applicable prototype | Return type | Description |
| --- | --- | --- |
| Prototype 1 | `const T &` | Returns a constant reference to one of value, lower, or upper; the referenced object must remain valid while the result is in use. |
| Prototype 2 | `const T &` | Returns a constant reference to one of value, lower, or upper; the referenced object must remain valid while the result is in use. |

## Constraints

- When enabled, library assertions make an extra comparison to verify that `compare(upper, lower)` is false. Equal bounds are valid.
- lower and upper must form a valid range under the selected comparison relation.
- compare must establish a strict weak ordering and must not modify the objects being compared.
- The returned reference does not extend the lifetime of value, lower, or upper.

## Example

### SIMT · Clamp a quantized residual

Limit each residual to the inclusive interval from -2 to 3. Use one thread per row in a one-dimensional grid. Input rows `-4, 1, 9` produce `-2, 1, 3`.

```cpp
#include <asc/std/algorithm>
#include <asc/std/cstddef>

__global__ void row_clamp(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int* row = input + 1 * i;
    output[i] = asc::std::clamp(row[0], -2, 3);
}
```

## Related APIs

- [API list for this header](asc_std_algorithm.md)
