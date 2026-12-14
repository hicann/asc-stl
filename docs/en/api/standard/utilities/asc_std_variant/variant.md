# asc::std::variant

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

Header: `<asc/std/variant>`.

`asc::std::variant` holds one active value from multiple alternative types.

Standard semantics reference: [cppreference `variant`](https://en.cppreference.com/w/cpp/header/variant).

## Declaration

```cpp
namespace asc::std {
template<class ...Types> class variant;
} // namespace asc::std
```

## Constraints

- Copy construction requires every alternative to be copy-constructible. Copy assignment also requires every alternative to be copy-assignable. The copy constructor is trivial when all copy constructors are trivial. Copy assignment is trivial when every alternative also has trivial copy assignment and destruction.
- On Host, copy assignment to a different alternative preserves the old value if copying the new alternative throws and moving it is nonthrowing. In other cases that construct the new alternative in place, a construction failure leaves the object valueless.
- When an assignment to the same active alternative throws, the active index stays unchanged and the state of the value is determined by that alternative type's assignment operation.

- Alternative types on the device side and the selected construction, assignment, and swap operations must not throw.

## Example

### SIMT · Load an integer or fractional gain

Mode zero uses an integer gain, mode one half the input as a floating gain. Return twice the selected gain. One thread handles each record. Input `[[0,3],[1,3]]` gives `[[6],[3]]`.

```cpp
#include <asc/std/variant>
#include <asc/std/cstddef>

__global__ void tile_variant_(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int* row = input + 2 * i;
    using Gain = asc::std::variant<int, float>;
    Gain gain(row[1]);
    if (row[0] == 1) {
        gain.emplace<1>(static_cast<float>(row[1]) * 0.5f);
    }
    output[i] = gain.index() == 0 ? 2 * asc::std::get<0>(gain) : static_cast<int>(2 * asc::std::get<1>(gain));
}
```

## Related APIs

- [API list for this header](asc_std_variant.md)
