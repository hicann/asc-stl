# asc::std::inclusive_scan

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

Combine the input elements in order and write the running value after each element. Addition is the default. The caller can also supply an operation and an initial value.

This page describes the sequentially executed overloads. The Device parallel submission entry point is [`asc::parallel::inclusive_scan`](../../../extension/device_parallel_algorithms_and_arguments/asc_algorithm/parallel_inclusive_scan.md); for its parameters, status return, and completion conditions, see the corresponding page.

Standard semantics reference: [cppreference `numeric`](https://en.cppreference.com/w/cpp/header/numeric).

## Function Prototype

### Prototype 1

```cpp
namespace asc::std {
template<class InputIterator, class OutputIterator, class BinaryO> constexpr OutputIterator inclusive_scan(InputIterator first, InputIterator last, OutputIterator result, BinaryO binary_op);
} // namespace asc::std
```

This prototype applies to `C++17+`, with availability in Host, AI Core SIMD programming, and AI Core SIMT programming.

### Prototype 2

```cpp
namespace asc::std {
template<class InputIterator, class OutputIterator, class T, class BinaryO> constexpr OutputIterator inclusive_scan(InputIterator first, InputIterator last, OutputIterator result, BinaryO binary_op, T init);
} // namespace asc::std
```

This prototype applies to `C++17+`, with availability in Host, AI Core SIMD programming, and AI Core SIMT programming.

### Prototype 3

```cpp
namespace asc::std {
template<class InputIterator, class OutputIterator> constexpr OutputIterator inclusive_scan(InputIterator first, InputIterator last, OutputIterator result);
} // namespace asc::std
```

This prototype applies to `C++17+`, with availability in Host, AI Core SIMD programming, and AI Core SIMT programming.

## Parameters

### Parameters of Prototype 1

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `InputIterator` | An input iterator, such as `const int*`. Dereferencing reads an element and incrementing advances to the next one. |
| `OutputIterator` | A writable output iterator, such as an `int*` pointing into the destination array. |
| `BinaryO` | The callable type of the binary operation for the prefix reduction: accepts the current partial sum and the current element. |

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `first` | Input | The starting iterator or pointer of the input range. |
| `last` | Input | The end position of the input range, exclusive. |
| `result` | Output | The first output position. Reserve one destination element for every input element. |
| `binary_op` | Input | The binary reduction operation object, which produces the prefix results including the current item as binary_op(current accumulated value, current element); the overload omitting this parameter uses `operator+`. |

### Parameters of Prototype 2

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `InputIterator` | An input iterator, such as `const int*`. Dereferencing reads an element and incrementing advances to the next one. |
| `OutputIterator` | A writable output iterator, such as an `int*` pointing into the destination array. |
| `T` | The type of the reduction initial value and the prefix results. |
| `BinaryO` | The callable type of the binary operation for the prefix reduction: accepts the current partial sum and the current element. |

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `first` | Input | The starting iterator or pointer of the input range. |
| `last` | Input | The end position of the input range, exclusive. |
| `result` | Output | The first output position. Reserve one destination element for every input element. |
| `binary_op` | Input | The binary reduction operation object, which produces the prefix results including the current item as binary_op(current accumulated value, current element); the overload omitting this parameter uses `operator+`. |
| `init` | Input | The reduction initial value, used as the starting accumulated value before the first output; it is counted into every output element. |

### Parameters of Prototype 3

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
| Prototype 3 | `OutputIterator` | Returns the position just after the last written result in the output range. |

## Constraints

- `[first, last)` must be a valid readable input range; starting from `result`, the same number of results must be writable.
- Each output includes the input at the current position; when an initial value is present, `init` is merged first, and when absent, the reduction starts from the first input element.
- Without an initial value, the standard requires the result of combining two input elements to be implicitly convertible to the input iterator's value type. With an initial value, the standard requires the results of `binary_op(init, init)`, `binary_op(init, *first)`, and `binary_op(*first, *first)` to be implicitly convertible to `T`.
- With or without an initial value, default addition and custom operations prefer an lvalue accumulator. If that call is ill-formed or its result is not implicitly convertible to the accumulator type, ASC-STL tries an rvalue accumulator. As an existing extension, ASC-STL accepts operations that require an rvalue accumulator even when an initial value is supplied.
- Overload resolution preserves the value category of `*first`. If dereferencing the iterator yields a proxy prvalue, the operation can take that proxy by value without copying or moving it.
- The operation results must be assignable back to the accumulation type; custom operations must not modify the input range or invalidate iterators. In-place computation with `result == first` is allowed.

## Example

### SIMT · Build cumulative histogram counts

Each thread reads four nonnegative bin counts. The default inclusive sum includes the current bin, so the last output is the group sample count. [2, 0, 3, 1] yields [2, 2, 5, 6]. The total must fit in int.

Launch a one-dimensional grid with at least `count` threads and use separate input and output buffers. Each thread runs the algorithm over its own range, so different records can be processed in parallel.

```cpp
#include <asc/std/numeric>

__global__ void histogram_cdf(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int* bins = input + 4 * i;
    asc::std::inclusive_scan(bins, bins + 4, output + 4 * i);
}
```

### SIMT · Track running peaks across chunks

Each record holds a history flag (0 or 1), a previous peak and three samples. One thread scans a chunk with the maximum operation. A fresh sequence uses the overload without an initial value. A continuing chunk starts with the previous peak. [0, 0, 3, 1, 5] yields [3, 3, 5] and [1, 6, 3, 1, 5] yields [6, 6, 6].

Launch a one-dimensional grid with at least `count` threads and use separate input and output buffers. Each thread runs the algorithm over its own range, so different records can be processed in parallel.

```cpp
#include <asc/std/numeric>

__global__ void running_peak(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int* record = input + 5 * i;
    const int* samples = record + 2;
    int* result = output + 3 * i;
    auto maximum = [](int a, int b) { return a < b ? b : a; };
    if (record[0] != 0) {
        asc::std::inclusive_scan(samples, samples + 3, result, maximum, record[1]);
    } else {
        asc::std::inclusive_scan(samples, samples + 3, result, maximum);
    }
}
```

## Related APIs

- [`asc::device_policy`](../../../runtime/execution_policies_and_status/asc_execution_policy_h/device_policy.md): the Device execution policy that specifies the Stream, temporary storage, and execution requirements.
