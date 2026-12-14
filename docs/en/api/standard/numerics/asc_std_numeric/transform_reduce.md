# asc::std::transform_reduce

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

Transform individual elements from one range or pairs of elements from two ranges, then combine the results with the initial value. The default two-range form adds each pair’s product to the initial value.

This page describes the sequentially executed overloads. The Device parallel submission entry point is [`asc::parallel::transform_reduce`](../../../extension/device_parallel_algorithms_and_arguments/asc_algorithm/parallel_transform_reduce.md); for its parameters, status return, and completion conditions, see the corresponding page.

Standard semantics reference: [cppreference `numeric`](https://en.cppreference.com/w/cpp/header/numeric).

## Function Prototype

### Prototype 1

```cpp
namespace asc::std {
template<class InputIterator, class T, class BinaryO, class UnaryO> [[nodiscard]] constexpr T transform_reduce(InputIterator first, InputIterator last, T initial, BinaryO reduce_operation, UnaryO transform_operation);
} // namespace asc::std
```

This prototype applies to `C++17+`, with availability in Host, AI Core SIMD programming, and AI Core SIMT programming.

### Prototype 2

```cpp
namespace asc::std {
template<class InputIterator1, class InputIterator2, class T, class BinaryOp1, class BinaryOp2> [[nodiscard]] constexpr T transform_reduce(InputIterator1 first1, InputIterator1 last1, InputIterator2 first2, T initial, BinaryOp1 reduce_operation, BinaryOp2 transform_op);
} // namespace asc::std
```

This prototype applies to `C++17+`, with availability in Host, AI Core SIMD programming, and AI Core SIMT programming.

### Prototype 3

```cpp
namespace asc::std {
template<class InputIterator1, class InputIterator2, class T> [[nodiscard]] constexpr T transform_reduce(InputIterator1 first1, InputIterator1 last1, InputIterator2 first2, T initial);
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
| `BinaryO` | The callable type of the binary reduction operation that merges each elementwise transformation result into the accumulated value. |
| `UnaryO` | The callable type of the unary transformation applied to a single input element. |

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `first` | Input | The starting iterator or pointer of the input range. |
| `last` | Input | The end position of the input range, exclusive. |
| `initial` | Input | The starting value. An empty input range returns this value. |
| `reduce_operation` | Input | The binary reduction operation object, which merges each elementwise transformation or combination result into the current accumulated value. |
| `transform_operation` | Input | The unary transformation operation object, applied to each element of the first range before taking part in the reduction. |

### Parameters of Prototype 2

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `InputIterator1` | An input iterator, such as `const int*`. Dereferencing reads an element and incrementing advances to the next one. |
| `InputIterator2` | An input iterator, such as `const int*`. Dereferencing reads an element and incrementing advances to the next one. |
| `T` | The type of the reduction initial value, the intermediate accumulated value, and the returned result. |
| `BinaryOp1` | The callable type of the binary reduction operation that merges each pairwise combination result into the accumulated value. |
| `BinaryOp2` | The callable type of the binary transformation that combines elements at corresponding positions of the two input ranges. |

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `first1` | Input | The starting iterator or pointer of the first input range. |
| `last1` | Input | The end position of the first input range, exclusive. |
| `first2` | Input | The starting iterator of the second input range; the length of this range must not be smaller than the first range. |
| `initial` | Input | The starting value. An empty input range returns this value. |
| `reduce_operation` | Input | The binary reduction operation object, which merges each elementwise transformation or combination result into the current accumulated value. |
| `transform_op` | Input | The binary combination operation object, applied to elements at corresponding positions of the two ranges. |

### Parameters of Prototype 3

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `InputIterator1` | An input iterator, such as `const int*`. Dereferencing reads an element and incrementing advances to the next one. |
| `InputIterator2` | An input iterator, such as `const int*`. Dereferencing reads an element and incrementing advances to the next one. |
| `T` | The type of the reduction initial value, the intermediate accumulated value, and the returned result. |

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `first1` | Input | The starting iterator or pointer of the first input range. |
| `last1` | Input | The end position of the first input range, exclusive. |
| `first2` | Input | The starting iterator of the second input range; the length of this range must not be smaller than the first range. |
| `initial` | Input | The starting value. An empty input range returns this value. |

## Return Value

| Applicable prototype | Return type | Description |
| --- | --- | --- |
| Prototype 1 | `T` | The initial value combined with each transformed element using `reduce_operation`. |
| Prototype 2 | `T` | The initial value combined with each pairwise `transform_op` result using `reduce_operation`. |
| Prototype 3 | `T` | The initial value plus the sum of the pairwise products. |

## Constraints

- The single input range must be a valid readable range; the two input range form requires at least as many readable elements starting from `first2` as there are in `[first1, last1)`.
- The transformation is performed first on a single input or on two corresponding inputs, then the results are reduced with the initial value; the operation results must be assignable back to `T`.
- The current implementation processes in input order; the transformation and reduction operations must not modify the input ranges or invalidate iterators.

## Example

### SIMT · Compute dot product, energy and squared distance for short embeddings

Each record holds two three-component vectors with integer values in [-255, 255]. One thread writes three values per pair. The default two-range overload gives the dot product. The single-range overload squares and sums the first vector’s components to measure its energy. The custom two-range overload sums squared component differences. Vectors (1, 2, 3) and (1, 4, 2) produce (15, 14, 5).

Launch a one-dimensional grid with at least `count` threads and use separate input and output buffers. Each thread runs the algorithm over its own range, so different records can be processed in parallel.

```cpp
#include <asc/std/numeric>

__global__ void score_embeddings(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int* a = input + 6 * i;
    const int* b = a + 3;
    auto add = [](int x, int y) { return x + y; };
    auto square = [](int x) { return x * x; };
    auto squared_distance = [](int x, int y) {
        const int delta = x - y;
        return delta * delta;
    };
    output[3 * i] = asc::std::transform_reduce(a, a + 3, b, 0);
    output[3 * i + 1] = asc::std::transform_reduce(a, a + 3, 0, add, square);
    output[3 * i + 2] = asc::std::transform_reduce(a, a + 3, b, 0, add, squared_distance);
}
```

## Related APIs

- [`asc::device_policy`](../../../runtime/execution_policies_and_status/asc_execution_policy_h/device_policy.md): the Device execution policy that specifies the Stream, temporary storage, and execution requirements.
