# asc::execution_status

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

头文件为 `<asc/execution>`。该类记录一次调用的结果。返回的状态带有 `[[nodiscard]]` 标记，调用者应先检查 `success()`。若返回 `false`，通过 `code()` 区分失败原因。异步提交成功后，仍须按接口要求等待工作完成。

## 声明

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

用 1 个 AIV 块启动，`out` 应为 `{1, 1, 17}`。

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

## 关联API

- [asc::execution_errc](execution_errc.md)
- [本头文件的接口列表](asc_execution.md)
