# asc::execution_errc::insufficient_storage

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

Include `<asc/execution>`. `asc::execution_errc::insufficient_storage` has value 2. The output or temporary storage supplied by the caller is too small.

## Declaration

Member of [`asc::execution_errc`](execution_errc.md).

```cpp
constexpr auto value = asc::execution_errc::insufficient_storage;
```

## Constraints

Available in host and device code. A default-constructed status indicates success. The status retains a native error number only when `code() == execution_errc::backend_error`. For every other category, `native_code()` returns zero.

## Example

### Host

Check the numeric value at compile time and verify that it differs from the other original enumerators.

```cpp
#include <asc/execution>

constexpr auto value = asc::execution_errc::insufficient_storage;
static_assert(value != asc::execution_errc::success, "documented states are distinct");
static_assert(value != asc::execution_errc::invalid_argument, "documented states are distinct");
static_assert(value != asc::execution_errc::backend_error, "documented states are distinct");
static_assert(static_cast<int>(value) == 2);
```

### Device

Launch one AIV block. Expect `out` to contain `{1, 0}`.

```cpp
#include <asc/execution>

__global__ __vector__ void check_insufficient_storage(__gm__ unsigned* out)
{
#if defined(__NPU_ARCH__)
    constexpr asc::execution_status s{asc::execution_errc::insufficient_storage};
    out[0] = s.code() == asc::execution_errc::insufficient_storage;
    out[1] = s.native_code();
#endif
}
```

## Related APIs

- [asc::execution_errc](execution_errc.md)
- [asc::execution_status](execution_status.md)
- [API list](asc_execution.md)
