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

- 开启断言时检查 `ts` 非空。不支持的时间基准仍返回 `0`。
- Host 调用成功后，时间保存在可写的 timespec 对象中，返回值表示采用的时间基准。

## 调用示例

### Host · 读取批次提交时刻的秒和纳秒

Host 用 `TIME_UTC` 取得批次提交时刻。返回值确认所用基准，纳秒字段必须在 `[0, 1000000000)` 内，成功后可把这两个字段作为元数据传给 Kernel。

```cpp
#include <asc/std/ctime>

bool timestamp_batch()
{
    asc::std::timespec submitted{};
    const int base = asc::std::timespec_get(&submitted, TIME_UTC);
    return base == TIME_UTC && submitted.tv_nsec >= 0 && submitted.tv_nsec < 1000000000L;
}
```

### 拒编 · 设备端日历时间接口的边界

设备端使用调用方传入的日历时间。直接查询 Host 日历时钟的调用在设备编译时会报告缺少成员。

```cpp
#include <asc/std/ctime>

__global__ __vector__ void rejected_device_timespec_get(__gm__ int* output)
{
    asc::std::timespec stamp{};
    output[0] = asc::std::timespec_get(&stamp, TIME_UTC);
}
```

## 关联API

- [本头文件的接口列表](asc_std_ctime.md)
