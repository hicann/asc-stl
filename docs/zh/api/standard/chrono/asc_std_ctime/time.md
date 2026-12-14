# asc::std::time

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

`asc::std::time`由`<asc/std/ctime>`提供，返回纪元以来的日历时间数值，宿主侧可用。

标准语义参考：[cppreference `ctime`](https://en.cppreference.com/w/cpp/header/ctime)。

## 函数原型

以下入口仅在Host提供。

```cpp
namespace asc::std {
[[nodiscard]] time_t time(time_t* timer) noexcept;
}
```

## 参数说明

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `timer` | 输出 | 可为空；非空时写入与返回值相同的日历时间。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `time_t` | 当前日历时间；无法取得时返回time_t(-1)。timer非空时同时把结果写入 *timer。 |

## 约束说明

- 返回纪元以来的日历时间数值，宿主侧可用。

## 调用示例

### Host · 为 Host 调度记录写入秒级时间戳

在提交工作前，为追踪记录填入日历时间。函数返回失败哨兵时不发布记录；成功时返回值与记录中的秒数相同。

```cpp
#include <asc/std/ctime>

bool stamp_dispatch()
{
    struct Dispatch {
        asc::std::time_t submitted;
    };
    Dispatch trace{};
    const auto result = asc::std::time(&trace.submitted);
    return result != static_cast<asc::std::time_t>(-1) && trace.submitted == result;
}
```

### 拒编 · 设备端日历时间接口的边界

设备端使用调用方传入的日历时间。直接查询 Host 日历时钟的调用在设备编译时会报告缺少成员。

```cpp
#include <asc/std/ctime>

__global__ __vector__ void rejected_device_time(__gm__ int* output)
{
    asc::std::time_t stamp{};
    output[0] = asc::std::time(&stamp) != -1;
}
```

## 关联API

- [本头文件的接口列表](asc_std_ctime.md)
