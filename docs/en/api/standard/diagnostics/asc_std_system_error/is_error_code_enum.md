# asc::std::is_error_code_enum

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

Tests whether `T` is registered as an error-code enumeration. The primary template gives `false`, including for `errc`.

Standard semantics reference: [cppreference `system_error`](https://en.cppreference.com/w/cpp/header/system_error).

## Declaration

```cpp
namespace asc::std {
template<class T> struct is_error_code_enum : false_type {};
} // namespace asc::std
```

## Constraints

Pass the type itself as `T`. No enumeration value is needed. For an instantiated trait `Trait`, `Trait::value_type` is `bool` and `Trait::type` is the inherited `true_type` or `false_type`. Reading `Trait::value`, calling `Trait{}()`, and converting `Trait{}` to `bool` give the same result.

## Example

### SIMT programming · summarize sampling error codes

A sampling operator records one application-defined `SampleCode` per point, with zero denoting success. Specializing `is_error_code_enum` for that type lets a generic kernel constrain its input at compile time. The specialization affects only the trait query. Each thread turns one sampling code into a failure flag.

```cpp
#include <asc/std/cstddef>
#include <asc/std/system_error>

enum class SampleCode : int { ok = 0, index_outside = 1, missing_channel = 2 };

namespace asc::std {
template<>
struct is_error_code_enum<SampleCode> : true_type {};
}

template<class Code>
__global__ void mark_failed_samples(const Code* codes, unsigned* failed, unsigned count)
{
    static_assert(asc::std::is_error_code_enum<Code>::value, "expected a registered error code");
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    failed[i] = static_cast<int>(codes[i]) != 0;
}
```

Instantiate with `SampleCode` and launch a one-dimensional grid covering `count` points. Both buffers hold `count` entries. Input `[ok, index_outside, missing_channel]` yields `[0, 1, 1]`. The zero-success convention belongs to this kernel, not to the trait.

## Related APIs

- [API list for this header](asc_std_system_error.md)
