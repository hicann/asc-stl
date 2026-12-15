# asc::execution_errc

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

头文件为 `<asc/execution>`。调用 `execution_status::code()` 可取得本次调用的结果类别。各接口可返回的类别见对应接口的返回值说明。

## 声明

```cpp
namespace asc {
enum class execution_errc : int {
    success = 0, invalid_argument = 1, insufficient_storage = 2,
    backend_error = 3, unsupported = 4, resource_exhausted = 5, timeout = 6
};
}  // namespace asc
```

| 枚举值 | 数值 | 含义 |
| --- | ---: | --- |
| `success` | 0 | 调用成功。异步提交成功后仍须按接口要求等待完成。 |
| `invalid_argument` | 1 | 接口在运行时检查参数并发现错误，例如无效的启动维度。 |
| `insufficient_storage` | 2 | 调用方提供的输出或临时存储容量不足。 |
| `backend_error` | 3 | 底层运行时调用失败，可通过 `native_code()` 读取后端错误码。 |
| `unsupported` | 4 | 当前环境或类型组合不支持所请求的操作。 |
| `resource_exhausted` | 5 | 请求的资源已耗尽。 |
| `timeout` | 6 | 等待超时。 |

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

用 1 个 AIV 块启动，`out` 应为 `{1}`。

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

## 关联API

- [asc::execution_status](execution_status.md)
- [本头文件的接口列表](asc_execution.md)
