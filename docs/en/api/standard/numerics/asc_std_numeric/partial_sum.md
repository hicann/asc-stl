# asc::std::partial_sum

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

Write the first element, then write the running sum after each subsequent element. Pass `binary_op` to use another operation in place of addition.

Standard semantics reference: [cppreference `numeric`](https://en.cppreference.com/w/cpp/header/numeric).

## Function Prototype

### Prototype 1

```cpp
namespace asc::std {
template<class InputIterator, class OutputIterator, class BinaryOperation> constexpr OutputIterator partial_sum(InputIterator first, InputIterator last, OutputIterator result, BinaryOperation binary_op);
} // namespace asc::std
```

### Prototype 2

```cpp
namespace asc::std {
template<class InputIterator, class OutputIterator> constexpr OutputIterator partial_sum(InputIterator first, InputIterator last, OutputIterator result);
} // namespace asc::std
```

## Parameters

### Parameters of Prototype 1

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `InputIterator` | An input iterator, such as `const int*`. Dereferencing reads an element and incrementing advances to the next one. |
| `OutputIterator` | A writable output iterator, such as an `int*` pointing into the destination array. |
| `BinaryOperation` | The callable type of the binary operation for the prefix reduction: accepts the current partial sum and the current element and returns the new partial sum. |

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `first` | Input | The starting iterator or pointer of the input range. |
| `last` | Input | The end position of the input range, exclusive. |
| `result` | Output | The first output position. Reserve one destination element for every input element. |
| `binary_op` | Input | The binary reduction operation object, which produces the prefix results as binary_op(current partial sum, current element); the overload omitting this parameter uses `operator+`. |

### Parameters of Prototype 2

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `InputIterator` | An input iterator, such as `const int*`. Dereferencing reads an element and incrementing advances to the next one. |
| `OutputIterator` | A writable output iterator, such as an `int*` pointing into the destination array. |

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `first` | Input | The starting iterator or pointer of the input range. |
| `last` | Input | The end position of the input range, exclusive. |
| `result` | Output | The first output position. Reserve one destination element for every input element. |

## Return Value

| Applicable prototype | Return type | Description |
| --- | --- | --- |
| Prototype 1 | `OutputIterator` | Returns the position just after the last written result in the output range. |
| Prototype 2 | `OutputIterator` | Returns the position just after the last written result in the output range. |

## Constraints

- `[first, last)` must be a valid readable input range; starting from `result`, the same number of results must be writable.
- The first output is the first input element; subsequent outputs merge the current accumulated value and the input element in order using `operator+` or `binary_op`.
- The operation results must be assignable to the value type of the input elements; the operations must not modify the input range or invalidate iterators. In-place computation with `result == first` is allowed.

## Example

### SIMT · Decode delta-coded sample rows

Each row contains a first sample followed by three adjacent differences. One thread accumulates them to reconstruct the four samples. [10, 2, -1, 4] gives [10, 12, 11, 15]. All intermediate sums must fit in int.

Launch a one-dimensional grid with at least `count` threads and use separate input and output buffers. Each thread runs the algorithm over its own range, so different records can be processed in parallel.

```cpp
#include <asc/std/numeric>

__global__ void decode_deltas(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int* deltas = input + 4 * i;
    asc::std::partial_sum(deltas, deltas + 4, output + 4 * i);
}
```

### SIMT · Accumulate enabled channel masks across stages

Each group holds three bitmaps of channels enabled at successive stages. Per thread, a custom bitwise OR accumulates the active channels through each stage. [1, 4, 2] produces [1, 5, 7].

Launch a one-dimensional grid with at least `count` threads and use separate input and output buffers. Each thread runs the algorithm over its own range, so different records can be processed in parallel.

```cpp
#include <asc/std/numeric>

__global__ void active_channels(const unsigned* input, unsigned* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const unsigned* masks = input + 3 * i;
    auto merge = [](unsigned a, unsigned b) { return a | b; };
    asc::std::partial_sum(masks, masks + 3, output + 3 * i, merge);
}
```

## Related APIs

- [API list for this header](asc_std_numeric.md)
