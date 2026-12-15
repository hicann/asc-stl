# asc::execution_status::code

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

Include `<asc/execution>`. Returns the outcome of the call as an [asc::execution_errc](execution_errc.md) value.

## Function Prototype

Member of [`asc::execution_status`](execution_status.md).

```cpp
// asc::execution_status
constexpr asc::execution_errc code() const noexcept;
```

## Parameters

No parameters.

## Return Value

| Return type | Description |
| --- | --- |
| `asc::execution_errc` | Returns the `execution_errc` common status category stored in this status. |

## Constraints

Available in host and device code. A default-constructed status indicates success. The status retains a native error number only when `code() == execution_errc::backend_error`. For every other category, `native_code()` returns zero.

## Example

### Host

Construct a successful status and a backend failure. `example()` should return `true`.

```cpp
#include <asc/execution>

bool example()
{
    asc::execution_status success;
    asc::execution_status failure(asc::execution_errc::backend_error, 17);
    return success.success() && success.code() == asc::execution_errc::success && success.native_code() == 0
        && !failure.success() && failure.code() == asc::execution_errc::backend_error && failure.native_code() == 17;
}
```

### Device

Launch one AIV block. Expect `out` to contain `{1, 1}`.

```cpp
#include <asc/execution>

__global__ __vector__ void read_code(__gm__ unsigned* out)
{
#if defined(__NPU_ARCH__)
    constexpr asc::execution_status ok{}, missing{asc::execution_errc::unsupported};
    out[0] = ok.code() == asc::execution_errc::success;
    out[1] = missing.code() == asc::execution_errc::unsupported;
#endif
}
```

## Related APIs

- [asc::execution_errc](execution_errc.md)
- [asc::execution_status](execution_status.md)
- [API list](asc_execution.md)
