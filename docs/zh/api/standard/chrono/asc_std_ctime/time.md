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

## Host 调用示例

传入 `&stored` 时，成功调用会把同一个时间值写入 `stored` 并作为返回值给出。

```cpp
#include <asc/std/ctime>

bool example()
{
    asc::std::time_t stored{};
    const auto observed = asc::std::time(&stored);
    return observed != static_cast<asc::std::time_t>(-1) && stored == observed;
}
```

## 调用示例

单核调用时，`out` 至少容纳 1 个 `int`。只有 Host 提供 time(time_t*)。在 Kernel 中处理日历秒值时，可以使用调用方事先取得的 time_t。本例用 42 秒演示传入值的处理，没有读取设备上的日历时钟。预期写入 `[42]`。

```cpp
#include <asc/std/ctime>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_ctime_time(__gm__ int* out)
{
    const s::time_t supplied = 42;
    out[0] = static_cast<int>(supplied);
}
```

以下设备编译反例尝试传入一个有效 time_t 指针。设备头文件不声明 time，编译器应拒绝此调用。

```cpp
#include <asc/std/ctime>

namespace s = asc::std;

extern "C" __global__ __vector__ void rejected_example_ctime_time(__gm__ int* out)
{
    s::time_t stored{};
    out[0] = static_cast<int>(s::time(&stored));
}
```

## 关联API

- [本头文件的接口列表](asc_std_ctime.md)
