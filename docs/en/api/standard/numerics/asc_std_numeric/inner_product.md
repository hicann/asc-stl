# asc::std::inner_product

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

Pair elements from the two ranges. By default, add each pair’s product to the initial value. The caller can supply separate operations for combining a pair and updating the running value.

Standard semantics reference: [cppreference `numeric`](https://en.cppreference.com/w/cpp/header/numeric).

## Function Prototype

### Prototype 1

```cpp
namespace asc::std {
template<class InputIterator1, class InputIterator2, class T, class BinaryOperation1, class BinaryOperation2> [[nodiscard]] constexpr T inner_product(InputIterator1 first1, InputIterator1 last1, InputIterator2 first2, T init, BinaryOperation1 binary_op1, BinaryOperation2 binary_op2);
} // namespace asc::std
```

### Prototype 2

```cpp
namespace asc::std {
template<class InputIterator1, class InputIterator2, class T> [[nodiscard]] constexpr T inner_product(InputIterator1 first1, InputIterator1 last1, InputIterator2 first2, T init);
} // namespace asc::std
```

## Parameters

### Parameters of Prototype 1

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `InputIterator1` | An input iterator, such as `const int*`. Dereferencing reads an element and incrementing advances to the next one. |
| `InputIterator2` | An input iterator, such as `const int*`. Dereferencing reads an element and incrementing advances to the next one. |
| `T` | The type of the reduction initial value, the intermediate accumulated value, and the returned result. |
| `BinaryOperation1` | The callable type of the binary reduction operation that merges each pairwise combination result into the accumulated value. |
| `BinaryOperation2` | The callable type of the binary transformation that combines elements at corresponding positions of the two input ranges. |

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `first1` | Input | The starting iterator or pointer of the first input range. |
| `last1` | Input | The end position of the first input range, exclusive. |
| `first2` | Input | The starting iterator of the second input range; the length of this range must not be smaller than the first range. |
| `init` | Input | The starting value. An empty input range returns this value. |
| `binary_op1` | Input | The binary reduction operation object, which merges the result of binary_op2 combining the corresponding elements of the two ranges into the current accumulated value. |
| `binary_op2` | Input | The binary combination operation object, applied to elements at corresponding positions of the two ranges; the overload omitting this parameter uses elementwise multiplication. |

### Parameters of Prototype 2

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
| `init` | Input | The starting value. An empty input range returns this value. |

## Return Value

| Applicable prototype | Return type | Description |
| --- | --- | --- |
| Prototype 1 | `T` | The value obtained by combining `init` with each result of `binary_op2` using `binary_op1`. |
| Prototype 2 | `T` | The initial value plus the sum of the pairwise products. |

## Constraints

- `[first1, last1)` must be a valid readable input range, and the second range starting from `first2` must have at least the same number of readable elements.
- The default overload multiplies elementwise and accumulates; custom overloads first call `binary_op2` to combine the corresponding elements, then call `binary_op1` to update the accumulated value.
- Inputs are processed in iteration order, and the operation results must be assignable back to `T`; the operations must not modify the input ranges or invalidate iterators.

## Example

### SIMT · Score pairs of image patches

Each record stores two consecutive triples of grayscale values in [0, 255]. Each thread returns two patch scores. The default overload computes the sum of pairwise products. The custom overload combines pairwise absolute differences with addition. For (1, 2, 3) and (1, 4, 2) the dot product is 15 and the sum of absolute differences is 3.

Launch a one-dimensional grid with at least `count` threads and use separate input and output buffers. Each thread runs the algorithm over its own range, so different records can be processed in parallel.

```cpp
#include <asc/std/numeric>

__global__ void compare_patches(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int* left = input + 6 * i;
    const int* right = left + 3;
    auto add = [](int a, int b) { return a + b; };
    auto distance = [](int a, int b) { return a < b ? b - a : a - b; };
    output[2 * i] = asc::std::inner_product(left, left + 3, right, 0);
    output[2 * i + 1] = asc::std::inner_product(left, left + 3, right, 0, add, distance);
}
```

## Related APIs

- [API list for this header](asc_std_numeric.md)
