# asc::execution_errc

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

Include `<asc/execution>`. Call `execution_status::code()` to identify the outcome of a call. Each function documents which categories it can return.

## Declaration

```cpp
namespace asc {
enum class execution_errc : int {
    success = 0, invalid_argument = 1, insufficient_storage = 2,
    backend_error = 3, unsupported = 4, resource_exhausted = 5, timeout = 6
};
}  // namespace asc
```

| Enumerator | Value | Meaning |
| --- | ---: | --- |
| `success` | 0 | The call succeeded. For an asynchronous submission, wait for completion as required by the interface. |
| `invalid_argument` | 1 | The function detected an invalid argument at run time, such as an invalid launch dimension. |
| `insufficient_storage` | 2 | The output or temporary storage supplied by the caller is too small. |
| `backend_error` | 3 | The underlying runtime call failed. Read the backend error number with `native_code()`. |
| `unsupported` | 4 | The operation is unavailable in this environment or for this combination of types. |
| `resource_exhausted` | 5 | The requested resource is exhausted. |
| `timeout` | 6 | The wait timed out. |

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

Launch one AIV block. Expect `out` to contain `{1}`.

```cpp
#include <asc/execution>

__global__ __vector__ void error_category(__gm__ unsigned* out)
{
#if defined(__NPU_ARCH__)
    constexpr asc::execution_status s{asc::execution_errc::invalid_argument};
    out[0] = s.code() == asc::execution_errc::invalid_argument;
#endif
}
```

## Related APIs

- [asc::execution_status](execution_status.md)
- [API list](asc_execution.md)
