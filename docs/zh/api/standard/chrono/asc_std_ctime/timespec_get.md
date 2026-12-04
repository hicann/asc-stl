# asc::std::timespec_get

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

头文件路径为：`<asc/std/ctime>`。

Host 上的 timespec_get 将 timespec 指针和时间基准 base 传给系统函数。TIME_UTC 请求当前日历时间。

标准语义参考：[cppreference `ctime`](https://en.cppreference.com/w/cpp/header/ctime)。

## 函数原型

以下入口仅在Host提供。

```cpp
namespace asc::std {
[[nodiscard]] int timespec_get(timespec* ts, int base) noexcept;
}
```

## 参数说明

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `ts` | 输出 | 输出时间结构；须指向有效可写timespec对象。 |
| `base` | 输入 | 时间基准；使用TIME_UTC请求当前日历时间。不支持的基准返回0。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `int` | 成功时返回base并写入ts；失败时返回0。 |

## 约束说明

- Host 调用成功后，时间保存在可写的 timespec 对象中，返回值表示采用的时间基准。

## Host 调用示例

读取当前 UTC 时间。成功时返回 `TIME_UTC`，纳秒字段位于 0 至 999999999 之间。

```cpp
#include <asc/std/ctime>

bool example()
{
    asc::std::timespec value{};
    const int status = asc::std::timespec_get(&value, TIME_UTC);
    return status == TIME_UTC && value.tv_nsec >= 0 && value.tv_nsec < 1000000000L;
}
```

## 调用示例

单核调用时，`out` 至少容纳 2 个 `int`。Kernel 可以处理由调用方提供的 timespec。示例把 3 秒、250000000 纳秒拆成整秒和剩余毫秒，得到 3、250。通过 TIME_UTC 向系统查询日历时间需要在 Host 调用 timespec_get。预期写入 `[3, 250]`。

```cpp
#include <asc/std/ctime>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_ctime_timespec_get(__gm__ int* out)
{
    const s::timespec supplied{3, 250000000L};
    out[0] = static_cast<int>(supplied.tv_sec);
    out[1] = static_cast<int>(supplied.tv_nsec / 1000000L);
}
```

此编译反例使用可写 timespec 指针和 TIME_UTC 参数。设备头文件没有 timespec_get 声明，不能发起该查询。

```cpp
#include <asc/std/ctime>

namespace s = asc::std;

extern "C" __global__ __vector__ void rejected_example_ctime_timespec_get(__gm__ int* out)
{
    s::timespec stamp{};
    out[0] = s::timespec_get(&stamp, TIME_UTC);
}
```

## 关联API

- [本头文件的接口列表](asc_std_ctime.md)
