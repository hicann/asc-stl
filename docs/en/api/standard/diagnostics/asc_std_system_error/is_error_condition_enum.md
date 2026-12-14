# asc::std::is_error_condition_enum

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

Header: `<asc/std/system_error>`.

Tests whether `T` is registered as an error-condition enumeration. The primary template gives `false`. The specialization for `errc` gives `true`.

Standard semantics reference: [cppreference `system_error`](https://en.cppreference.com/w/cpp/header/system_error).

## Declaration

```cpp
namespace asc::std {
template<class T> struct is_error_condition_enum : false_type {};
template<> struct is_error_condition_enum<errc> : true_type {};
} // namespace asc::std
```

## Constraints

The specialization matches the exact type. Both `const errc` and `errc&` select the primary template. For an instantiated trait `Trait`, `Trait::value_type` is `bool` and `Trait::type` is the inherited `true_type` or `false_type`. Reading `Trait::value`, calling `Trait{}()`, and converting `Trait{}` to `bool` give the same result.

## Example

### SIMT programming · select records that need a larger output buffer

An upstream formatting operator writes one `asc::std::errc` per record. The next kernel builds a mask for a selected condition so matching records can be retried separately. The template uses `is_error_condition_enum` to constrain the condition type. This header already registers `errc`.

```cpp
#include <asc/std/cstddef>
#include <asc/std/system_error>

template<class Condition>
__global__ void select_retry_records(const Condition* conditions, Condition target,
                                     unsigned* retry, unsigned count)
{
    static_assert(asc::std::is_error_condition_enum<Condition>::value, "expected an error condition");
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    retry[i] = conditions[i] == target;
}
```

Instantiate with `asc::std::errc` and pass `asc::std::errc::value_too_large` as the target. Each thread in a one-dimensional grid owns one record. Both buffers contain `count` entries. Success, insufficient output space and an invalid argument produce `[0, 1, 0]`.

## Related APIs

- [API list for this header](asc_std_system_error.md)
