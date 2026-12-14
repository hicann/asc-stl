# asc::std::holds_alternative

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

`asc::std::holds_alternative` determines whether the current active alternative is the specified unique type.

Standard semantics reference: [cppreference `variant`](https://en.cppreference.com/w/cpp/header/variant).

## Function Prototype

```cpp
namespace asc::std {
template<class T, class ...Types> [[nodiscard]] constexpr bool holds_alternative(const variant<Types...>& value) noexcept;
} // namespace asc::std
```

## Parameters

**Template Parameters**

| Parameter | Description |
| --- | --- |
| `T` | The alternative type to check for; it must occur exactly once in Types.... |
| `Types` | The list of alternative types of the variant. |

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `value` | Input | The variant object being checked; determines whether its current active alternative is T. |

## Return Value

| Return type | Description |
| --- | --- |
| `bool` | Returns `true` when the condition holds, `false` otherwise. |

## Constraints

- Returns `false` when the object has no active alternative.

- Alternative types on the device side and the selected construction, assignment, and swap operations must not throw.

## Example

### SIMT · Check for a floating-point scale

Store negative error codes as integers and valid scales as floats. One thread handles each record. Input `[[-1],[0],[6]]` gives `[[0],[1],[1]]`.

```cpp
#include <asc/std/variant>
#include <asc/std/cstddef>

__global__ void tile_variant_holds_alternative(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int raw = input[i];
    asc::std::variant<int, float> parameter(raw);
    if (raw >= 0) {
        parameter.emplace<1>(static_cast<float>(raw));
    }
    output[i] = asc::std::holds_alternative<float>(parameter);
}
```

### SIMD · Copy tiles with a validated control field

Each 16-word record contains a channel from 0 to 3 in word zero and eight payload words in its second half. The vector core validates the channel in its control section. Valid rows are transferred and invalid rows retain their existing output slot. Align both buffers to 32 bytes and launch a core per record.

```cpp
#include <asc/std/variant>
#include <asc/std/cstddef>
#include "c_api/asc_simd.h"

__global__ __vector__ void copy_active_variant(__gm__ int* records, __gm__ int* output, unsigned count)
{
    asc_init();
    const auto row = static_cast<asc::std::size_t>(block_idx);
    if (row >= count) {
        return;
    }
    const int field = records[16 * row];
    asc::std::variant<asc::std::monostate, int> channel;
    if (field >= 0 && field < 4) {
        channel.emplace<1>(field);
    }
    if (!asc::std::holds_alternative<int>(channel)) {
        return;
    }
    __ubuf__ int payload[8];
    asc_copy_gm2ub(payload, records + 16 * row + 8, sizeof(payload));
    asc_sync_notify(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 8 * row, payload, sizeof(payload));
    asc_sync();
}
```

## Related APIs

- [API list for this header](asc_std_variant.md)
