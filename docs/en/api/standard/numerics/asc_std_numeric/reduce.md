# asc::std::reduce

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

Header: `<asc/std/numeric>`.

Combine a range of elements into a single value. Addition is the default. The caller can supply an initial value and a binary operation. This implementation reads the elements in input order.

This page describes the sequentially executed overloads. The Device parallel submission entry point is [`asc::parallel::reduce`](../../../extension/device_parallel_algorithms_and_arguments/asc_algorithm/parallel_reduce.md); for its parameters, status return, and completion conditions, see the corresponding page.

Standard semantics reference: [cppreference `numeric`](https://en.cppreference.com/w/cpp/header/numeric).

## Function Prototype

### Prototype 1

```cpp
namespace asc::std {
template<class InputIterator, class T, class BinaryO> [[nodiscard]] constexpr T reduce(InputIterator first, InputIterator last, T init, BinaryO binary_op);
} // namespace asc::std
```

This prototype applies to `C++17+`, with availability in Host, AI Core SIMD programming, and AI Core SIMT programming.

### Prototype 2

```cpp
namespace asc::std {
template<class InputIterator, class T> [[nodiscard]] constexpr T reduce(InputIterator first, InputIterator last, T init);
} // namespace asc::std
```

This prototype applies to `C++17+`, with availability in Host, AI Core SIMD programming, and AI Core SIMT programming.

### Prototype 3

```cpp
namespace asc::std {
template<class InputIterator> [[nodiscard]] constexpr typename iterator_traits<InputIterator>::value_type reduce(InputIterator first, InputIterator last);
} // namespace asc::std
```

This prototype applies to `C++17+`, with availability in Host, AI Core SIMD programming, and AI Core SIMT programming.

## Parameters

### Parameters of Prototype 1

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `InputIterator` | An input iterator, such as `const int*`. Dereferencing reads an element and incrementing advances to the next one. |
| `T` | The type of the reduction initial value, the intermediate accumulated value, and the returned result. |
| `BinaryO` | A callable that accepts the running value and one input element. Its result must be assignable to `T`. |

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `first` | Input | The starting iterator or pointer of the input range. |
| `last` | Input | The end position of the input range, exclusive. |
| `init` | Input | The starting value. An empty input range returns this value. |
| `binary_op` | Input | The binary reduction operation object, which merges step by step as binary_op(current accumulated value, current element); the overload omitting this parameter uses `operator+`. |

### Parameters of Prototype 2

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `InputIterator` | An input iterator, such as `const int*`. Dereferencing reads an element and incrementing advances to the next one. |
| `T` | The type of the reduction initial value, the intermediate accumulated value, and the returned result. |

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `first` | Input | The starting iterator or pointer of the input range. |
| `last` | Input | The end position of the input range, exclusive. |
| `init` | Input | The starting value. An empty input range returns this value. |

### Parameters of Prototype 3

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `InputIterator` | An input iterator, such as `const int*`. Dereferencing reads an element and incrementing advances to the next one. |

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `first` | Input | The starting iterator or pointer of the input range. |
| `last` | Input | The end position of the input range, exclusive. |

## Return Value

| Applicable prototype | Return type | Description |
| --- | --- | --- |
| Prototype 1 | `T` | The result of combining `init` and all input elements with `binary_op`. |
| Prototype 2 | `T` | The initial value plus all input elements. |
| Prototype 3 | `typename iterator_traits<InputIterator>::value_type` | The sum of the elements, starting from a value-initialized object of the element type. |

## Constraints

- `[first, last)` must be a valid readable input range.
- The current implementation reduces in input order, updating the accumulated value with `operator+` or `binary_op`; the operation results must be assignable back to the result type.
- The overload without an initial value uses a value-initialized object of the input element value type as the initial value; an empty range returns the initial value.

## Example

For a single-core launch, `out` must hold at least 6 `int` values. The two int pointers bound three elements. With no initial value, addition starts at zero and gives 9. Supplying 10 gives 19. Supplying 1 and multiplication gives 24. The last three calls use an empty range. With no initial value the result is value-initialized int (0). The other forms preserve −7 and 5 respectively. Expected output in order: `[9, 19, 24, 0, -7, 5]`.

```cpp
#include <asc/std/numeric>
#include <asc/std/functional>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_reduce(__gm__ int* out)
{
    int data[] = {2, 3, 4};
    out[0] = s::reduce(data, data + 3);
    out[1] = s::reduce(data, data + 3, 10);
    out[2] = s::reduce(data, data + 3, 1, s::multiplies<int>{});
    out[3] = s::reduce(data, data);
    out[4] = s::reduce(data, data, -7);
    out[5] = s::reduce(data, data, 5, s::multiplies<int>{});
}
```

## Related APIs

- [`asc::device_policy`](../../../runtime/execution_policies_and_status/asc_execution_policy_h/device_policy.md): the Device execution policy that specifies the Stream, temporary storage, and execution requirements.
