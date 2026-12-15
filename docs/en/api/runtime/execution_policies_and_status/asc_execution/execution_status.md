# asc::execution_status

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

Include `<asc/execution>`. This class records the outcome of a call. The class is marked `[[nodiscard]]`. Check `success()` and use `code()` to identify the cause of a failure. After a successful asynchronous submission, wait for completion as required by the interface.

## Declaration

```cpp
namespace asc {
class [[nodiscard]] execution_status {
public:
    constexpr execution_status() noexcept = default;
    constexpr explicit execution_status(execution_errc code, int native_code = 0) noexcept;
    constexpr bool success() const noexcept;
    constexpr execution_errc code() const noexcept;
    constexpr int native_code() const noexcept;
};
}  // namespace asc
```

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

Launch one AIV block. Expect `out` to contain `{1, 1, 17}`.

```cpp
#include <asc/execution>
__global__ __vector__ void read_status(__gm__ unsigned* out)
{
#if defined(__NPU_ARCH__)
    constexpr asc::execution_status ok{};
    constexpr asc::execution_status bad{asc::execution_errc::invalid_argument};
    constexpr asc::execution_status backend{asc::execution_errc::backend_error, 17};
    out[0] = ok.success();
    out[1] = bad.code() == asc::execution_errc::invalid_argument;
    out[2] = backend.native_code();
#endif
}
```

## Related APIs

- [asc::execution_errc](execution_errc.md)
- [API list](asc_execution.md)
