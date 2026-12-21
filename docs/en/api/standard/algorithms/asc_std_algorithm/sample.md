# asc::std::sample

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

`asc::std::sample` randomly selects a specified number of elements from the input range; it executes sequentially within the execution entity where the caller resides.

Standard semantics reference: [cppreference `algorithm`](https://en.cppreference.com/w/cpp/header/algorithm).

## Function Prototype

```cpp
namespace asc::std {
template <class PopulationIterator, class SampleIterator, class Distance, class UniformRandomNumberGenerator>
SampleIterator sample(PopulationIterator first, PopulationIterator last, SampleIterator output_iter, Distance n,
    UniformRandomNumberGenerator&& g);
}  // namespace asc::std
```

## Parameters

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `PopulationIterator` | Iterator type used to traverse the population (input) range; must satisfy at least the input iterator traversal capability. |
| `SampleIterator` | Output iterator type used to write the sampling results; when the population is a forward iterator, the results preserve the original relative order. |
| `Distance` | Integer type representing the sample count and range distances. |
| `UniformRandomNumberGenerator` | Uniform random number generator type; invoked in the form g(), with a return value convertible to an unsigned integer. |

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `first` | Input | Iterator or pointer to the start of the population (input) range. |
| `last` | Input | End position of the population (input) range, exclusive. |
| `output_iter` | Output | Output iterator for writing the sampling results; the destination range must have capacity for at least min(n, input range length) elements. |
| `n` | Input | Desired number of elements to sample; the actual number written does not exceed min(n, input range length). |
| `g` | Input/Output | Uniform random number generator object that produces random numbers when invoked in the form g(); its state is advanced during sampling. |

## Return Value

| Return type | Description |
| --- | --- |
| `SampleIterator` | Returns the position after the last written element in the output range. |

## Constraints

- Library assertions check `n >= 0` before shifting or sampling. Zero is a valid count.
- `n >= 0`; the output range must be able to hold `min(n, input length)` elements.
- If the population satisfies only the input iterator requirements, the output iterator must support random access; when the population is a forward iterator, an ordinary output iterator may be used, and the relative order of the selected elements is preserved.

- The random number engine is provided by the caller and must satisfy the URBG requirements.
- Returns the end iterator of the sampled output range.

## Example

### SIMT · Sample candidate channels without replacement

Sample two of four distinct channel IDs without replacement. Use a per-record seed, so no input position can be selected twice. For input `[2,7,9,11]` the selected IDs come from these channels. Exact choices depend on the engine and implementation.

```cpp
#include <asc/std/algorithm>
#include <asc/std/cstddef>
#include <asc/std/random>

__global__ void schedule_sample(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int* row = input + 4 * i;
    asc::std::minstd_rand engine(static_cast<unsigned>(i) + 1u);
    asc::std::sample(row, row + 4, output + 2 * i, 2, engine);
}
```

## Related APIs

- [API list for this header](asc_std_algorithm.md)
