# asc::std::chrono::month_weekday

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

头文件路径为：`<asc/std/chrono>`。

`asc::std::chrono::month_weekday`组合月份与`weekday_indexed`，例如某月第2个星期二；不含年份，无法判断第5个星期是否实际存在。

标准语义参考：[cppreference `chrono`](https://en.cppreference.com/w/cpp/header/chrono)。

## 声明

```cpp
namespace asc::std::chrono {
class month_weekday;
} // namespace asc::std::chrono
```

## 约束说明

- 日历字段和计时值的运算可在Host与支持的AI Core编程模式使用；日期有效性由相应`ok()`成员判断。

## 调用示例

每条排程按顺序读取月、星期（周日为 0）、月内周次。取排程的星期编号作为路由字段。 输入 [2, 4, 5, 2, 5, 2, 11, 0, 1]，按行输出 [4, 5, 0]。

```cpp
#include <asc/std/chrono>
#include <asc/std/cstddef>

__global__ void schedule_chrono_month_weekday(const int* input, int* output, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    const unsigned month = static_cast<unsigned>(input[3 * row]);
    const unsigned weekday = static_cast<unsigned>(input[3 * row + 1]);
    const unsigned index = static_cast<unsigned>(input[3 * row + 2]);
    using Rule = asc::std::chrono::month_weekday;
    Rule rule{asc::std::chrono::month{month} / asc::std::chrono::weekday{weekday}[index]};
    output[row] = static_cast<int>(rule.weekday_indexed().weekday().c_encoding());
}
```

## 关联API

- [本头文件的接口列表](asc_std_chrono.md)
