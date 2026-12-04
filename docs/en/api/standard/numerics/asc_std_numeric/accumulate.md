# asc::std::accumulate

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

Start with `init` and add each input element in order. Pass `binary_op` to combine the running value with each element using a different operation.

Standard semantics reference: [cppreference `numeric`](https://en.cppreference.com/w/cpp/header/numeric).

## Function Prototype

### Prototype 1

```cpp
namespace asc::std {
template<class InputIterator, class T, class BinaryOperation> [[nodiscard]] constexpr T accumulate(InputIterator first, InputIterator last, T init, BinaryOperation binary_op);
} // namespace asc::std
```

### Prototype 2

```cpp
namespace asc::std {
template<class InputIterator, class T> [[nodiscard]] constexpr T accumulate(InputIterator first, InputIterator last, T init);
} // namespace asc::std
```

## Parameters

### Parameters of Prototype 1

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `InputIterator` | An input iterator, such as `const int*`. Dereferencing reads an element and incrementing advances to the next one. |
| `T` | The type of the reduction initial value, the intermediate accumulated value, and the returned result. |
| `BinaryOperation` | The type of the binary operation callable that merges the accumulated value step by step: accepts the accumulated value T and the value obtained by dereferencing the input iterator, and returns a result convertible to T. |

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `first` | Input | The starting iterator or pointer of the input range. |
| `last` | Input | The end position of the input range, exclusive. |
| `init` | Input | The starting value. An empty input range returns this value. |
| `binary_op` | Input | The binary reduction operation object, which merges the initial value and each element step by step as binary_op(current accumulated value, current element); the overload omitting this parameter uses `operator+`. |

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

## Return Value

| Applicable prototype | Return type | Description |
| --- | --- | --- |
| Prototype 1 | `T` | The final value after applying `binary_op` to the running value and each element, starting with `init`. |
| Prototype 2 | `T` | The initial value plus all input elements. |

## Constraints

- `[first, last)` must be a valid readable input range.
- The default overload accumulates as `init + *first`; the custom overload accumulates as `binary_op(init, *first)`, and the result must be assignable back to `T`.
- Inputs are processed in iteration order; the accumulated object is passed to the operation by move semantics. The operation must not modify the input range or invalidate iterators.

## Example

For a single-core launch, `out` must hold at least 4 `int` values. Fold three int values in order. Addition starting at 10 gives 19. Multiplication starting at 1 gives 24. Equal pointers describe an empty range, so the result is the initial value 10. A short input range and a long initial value of 20 produce a long result of 22. Expected output in order: `[19, 24, 10, 22]`.

```cpp
#include <asc/std/numeric>
#include <asc/std/functional>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_accumulate(__gm__ int* out)
{
    int data[] = {2, 3, 4};
    out[0] = s::accumulate(data, data + 3, 10);
    out[1] = s::accumulate(data, data + 3, 1, s::multiplies<int>{});
    out[2] = s::accumulate(data, data, 10);
    const short samples[] = {-4, 6};
    out[3] = s::accumulate(samples, samples + 2, 20L);
}
```

## Related APIs

- [API list for this header](asc_std_numeric.md)

[Complete usage example](../../../../../../examples/standard/array_statistics/README_en.md).
