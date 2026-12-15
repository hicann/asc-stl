# asc::execution_status::success

## 产品支持情况

<!-- npu="950" id1 -->
- Ascend 950PR&950DT系列产品：支持
<!-- end id1 -->
<!-- npu="A3" id2 -->
- Atlas A3系列产品：不支持
<!-- end id2 -->
<!-- npu="910b" id3 -->
- Atlas A2系列产品：不支持
<!-- end id3 -->
<!-- npu="310b" id4 -->
- Atlas 200I/500 A2推理产品：不支持
<!-- end id4 -->
<!-- npu="310p" id5 -->
- Atlas推理系列产品AI Core：不支持
<!-- end id5 -->
<!-- npu="310p" id6 -->
- Atlas推理系列产品Vector Core：不支持
<!-- end id6 -->
<!-- npu="910" id7 -->
- Atlas训练系列产品：不支持
<!-- end id7 -->

## 功能说明

头文件为 `<asc/execution>`。判断 `code()` 是否等于 `asc::execution_errc::success`。

## 函数原型

所属类型为 [`asc::execution_status`](execution_status.md)。

```cpp
// asc::execution_status
constexpr bool success() const noexcept;
```

## 参数说明

无参数。

## 返回值说明

当对象的 `code()` 等于 `asc::execution_errc::success` 时返回 `true`，其余情况返回 `false`。

## 约束说明

可在 Host 和 Device 代码中使用。默认构造的状态表示成功。只有 `code() == execution_errc::backend_error` 时才保留底层错误码，其他类别的 `native_code()` 均为 0。

## 调用示例

### Host

创建一个成功状态和一个后端错误状态。`example()` 应返回 `true`。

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

用 1 个 AIV 块启动，`out` 应为 `{1, 0}`。

```cpp
#include <asc/execution>

__global__ __vector__ void check_success(__gm__ unsigned* out)
{
#if defined(__NPU_ARCH__)
    constexpr asc::execution_status ok{}, expired{asc::execution_errc::timeout};
    out[0] = ok.success();
    out[1] = expired.success();
#endif
}
```

## 关联API

- [asc::execution_errc](execution_errc.md)
- [asc::execution_status](execution_status.md)
- [本头文件的接口列表](asc_execution.md)
