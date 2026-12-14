# asc::std::chrono::year_month_weekday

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

`asc::std::chrono::year_month_weekday`表示某年某月第n次出现的指定星期；`ok()`还检查第5次出现是否落在该月内。

标准语义参考：[cppreference `chrono`](https://en.cppreference.com/w/cpp/header/chrono)。

## 声明

```cpp
namespace asc::std::chrono {
class year_month_weekday;
} // namespace asc::std::chrono
```

## 约束说明

- 日历字段和计时值的运算可在Host与支持的AI Core编程模式使用；日期有效性由相应`ok()`成员判断。

## 调用示例

每条排程按顺序读取年、月、星期（周日为 0）、月内周次。将规则解析为从纪元起的日序号，用于按日分区。 输入 [2024, 2, 4, 5, 2025, 2, 5, 2, 2025, 11, 0, 1]，按行输出 [19782, 20133, 20394]。

```cpp
#include <asc/std/chrono>
#include <asc/std/cstddef>

__global__ void schedule_chrono_year_month_weekday(const int* input, int* output, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    const int year = input[4 * row];
    const unsigned month = static_cast<unsigned>(input[4 * row + 1]);
    const unsigned weekday = static_cast<unsigned>(input[4 * row + 2]);
    const unsigned index = static_cast<unsigned>(input[4 * row + 3]);
    using Rule = asc::std::chrono::year_month_weekday;
    Rule rule{asc::std::chrono::year{year} / asc::std::chrono::month{month} / asc::std::chrono::weekday{weekday}[index]};
    const auto dispatch = static_cast<asc::std::chrono::sys_days>(rule);
    output[row] = static_cast<int>(dispatch.time_since_epoch().count());
}
```

## 关联API

- [本头文件的接口列表](asc_std_chrono.md)
