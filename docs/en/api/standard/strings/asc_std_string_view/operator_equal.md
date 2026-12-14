# `asc::std::operator==` (string_view)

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

Header: `<asc/std/string_view>`.

Compares character sequence contents and lengths according to the character traits `T`. Ordered comparison uses lexicographic order. The three forms accept two views, and values implicitly convertible to a view on either side; pointer addresses are not compared.

## Function Prototype

The following are function template declarations in the `asc::std` namespace; execution-space macros are omitted.

```cpp
template<class C, class T>
constexpr bool operator==(basic_string_view<C, T> left, basic_string_view<C, T> right) noexcept;

template<class C, class T, int = 1>
constexpr bool operator==(basic_string_view<C, T> left, type_identity_t<basic_string_view<C, T>> right) noexcept;

template<class C, class T, unsigned int = 2>
constexpr bool operator==(type_identity_t<basic_string_view<C, T>> left, basic_string_view<C, T> right) noexcept;
```

## Parameters

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `left` | Input | Left operand of the comparison; the comparison does not modify it. |
| `right` | Input | Right operand of the comparison; the comparison does not modify it. |

`C` is the character type and `T` is the character traits type. The unnamed integer template parameter only distinguishes overloads and does not need to be passed explicitly.

## Return Value

Returns `bool`, which is `true` when the comparison relation holds and `false` otherwise.

## Constraints

- The character range referenced by the view must be readable and remain alive for the duration of the call; a string literal conversion determines the length by its terminator.
- In AI Core SIMD programming, plain character pointers apply to the local or generic address space.

- In an AIV kernel built with CANN 9.2.2, the literal `"OK"` resides in GM. The SIMD example constructs both views over local character arrays to satisfy the comparison’s address-space requirements.

## Example

### SIMD Expand a tile tag to an element mask

Each input tag has two chars without a terminator. Each output tile holds eight unsigned values. One core copies its tag into a local array and compares it with "OK" in control code. A vector function broadcasts the resulting flag over the tile. Input tags "OK", "NO" produce eight ones followed by eight zeros. Align the output to 32 bytes.

```cpp
#include <asc/std/string_view>
#include "c_api/asc_simd.h"

__simd_vf__ inline void fill_mask(__ubuf__ unsigned* dst, unsigned flag)
{
    unsigned length = 8;
    vector_bool active = asc_update_mask_b32(length);
    vector_uint32_t v;
    asc_duplicate_scalar(v, flag, active);
    asc_storealign(dst, v, active);
}

__global__ __vector__ void expand_tile_tag(__gm__ char* input, __gm__ unsigned* output, unsigned count)
{
    asc_init();
    const auto row = static_cast<asc::std::size_t>(block_idx);
    if (row >= count) {
        return;
    }
    const char label[] = {input[2 * row], input[2 * row + 1]};
    const asc::std::string_view tag(label, 2);
    const char accepted[] = {'O', 'K'};
    const unsigned flag = tag == asc::std::string_view(accepted, 2);
    __ubuf__ unsigned mask[8];
    fill_mask(mask, flag);
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 8 * row, mask, sizeof(mask));
    asc_sync();
}
```

### SIMT Match class keys with a wildcard

Each record holds two adjacent two-character class keys. A pair matches if the views are equal or either key equals the literal `"**"`. Pairs `(A1,A1)`, `(A1,B2)`, `(**,B2)`, `(A1,**)` produce [1, 0, 1, 1]. No terminator is needed for the two-character fields.

```cpp
#include <asc/std/string_view>

__global__ void match_class_keys(const char* input, unsigned* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const char* keys = input + 4 * i;
    const asc::std::string_view left(keys, 2);
    const asc::std::string_view right(keys + 2, 2);
    output[i] = left == right || left == "**" || "**" == right;
}
```

## Related Comparison Interfaces

Other type overloads from the original combined page are now covered separately in: [variant](../../utilities/asc_std_variant/operator_equal.md), [array](../../containers/asc_std_array/operator_equal.md), [optional](../../utilities/asc_std_optional/operator_equal.md), [pair](../../utilities/asc_std_utility/pair_operator_equal.md), [scoped_allocator](../../memory_management/asc_std_scoped_allocator/operator_equal.md), [complex](../../numerics/asc_std_complex/operator_equal.md), [philox_engine](../../numerics/asc_std_random/philox_engine_operator_equal.md), [uniform_real_distribution](../../numerics/asc_std_random/uniform_real_distribution_operator_equal.md), [uniform_real_distribution_param_type](../../numerics/asc_std_random/uniform_real_distribution_param_type_operator_equal.md).
