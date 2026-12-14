# asc::std::unexpect_t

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

Header: `<asc/std/expected>`.

`asc::std::unexpect_t` marks the form of constructing an expected in place from an error value.

Standard semantics reference: [cppreference `expected`](https://en.cppreference.com/w/cpp/header/expected).

## Declaration

```cpp
namespace asc::std {
struct unexpect_t;
} // namespace asc::std
```

## Constraints

- This tag selects the error in-place construction of expected; it contains no value or error storage and has no Value/Error template parameters.

## Example

### SIMT · Select the tagged error constructor

Nonnegative inputs are usable tile IDs. Negative input indicates an invalid ID. Emit the selected value or diagnostic record. One thread handles each record. Input `[[0],[4],[-1]]` gives `[[0],[4],[-3]]`.

```cpp
#include <asc/std/expected>
#include <asc/std/cstddef>

__global__ void tile_expected_unexpect_t(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int raw = input[i];
    using Channel = asc::std::expected<int, int>;
    constexpr asc::std::unexpect_t failure = asc::std::unexpect;
    const Channel channel = raw >= 0 ? Channel(raw) : Channel(failure, 3);
    output[i] = channel ? *channel : -channel.error();
}
```

## Related APIs

- [API list for this header](asc_std_expected.md)
