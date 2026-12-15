# 头文件asc/execution

提供 Host 和 Device 共用的执行状态类型及错误类别。

## 使用方式

```cpp
#include <asc/execution>
```

## API列表

| API | 类型 | C++ 模式 | 可用位置 | 产品支持 |
| --- | --- | --- | --- | --- |
| [asc::execution_errc](execution_errc.md) | 枚举 | C++17+ | Host、Device | Ascend 950 |
| [asc::execution_errc::backend_error](execution_errc_backend_error.md) | 枚举值 | C++17+ | Host、Device | Ascend 950 |
| [asc::execution_errc::insufficient_storage](execution_errc_insufficient_storage.md) | 枚举值 | C++17+ | Host、Device | Ascend 950 |
| [asc::execution_errc::invalid_argument](execution_errc_invalid_argument.md) | 枚举值 | C++17+ | Host、Device | Ascend 950 |
| [asc::execution_errc::success](execution_errc_success.md) | 枚举值 | C++17+ | Host、Device | Ascend 950 |
| [asc::execution_errc::unsupported](execution_errc.md) | 枚举值 | C++17+ | Host、Device | Ascend 950 |
| [asc::execution_errc::resource_exhausted](execution_errc.md) | 枚举值 | C++17+ | Host、Device | Ascend 950 |
| [asc::execution_errc::timeout](execution_errc.md) | 枚举值 | C++17+ | Host、Device | Ascend 950 |
| [asc::execution_status](execution_status.md) | 类 | C++17+ | Host、Device | Ascend 950 |
| [asc::execution_status::code](execution_status_code.md) | 成员函数 | C++17+ | Host、Device | Ascend 950 |
| [asc::execution_status::execution_status](execution_status_execution_status.md) | 构造函数 | C++17+ | Host、Device | Ascend 950 |
| [asc::execution_status::native_code](execution_status_native_code.md) | 成员函数 | C++17+ | Host、Device | Ascend 950 |
| [asc::execution_status::success](execution_status_success.md) | 成员函数 | C++17+ | Host、Device | Ascend 950 |

## 如何处理返回状态

返回 `execution_status` 的接口应检查 `success()`。该类型带有 `[[nodiscard]]` 标记。失败时用 `code()` 区分原因。只有 `backend_error` 保留后端原生错误码，其余类别的 `native_code()` 返回 0。各状态的数值和含义见 [execution_errc](execution_errc.md)。

对于直接写入结果并返回 `void` 的定长计算，请在调用前满足长度、地址和数值等先决条件。关闭库内断言不会禁用有状态接口的运行期错误报告。
