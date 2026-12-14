# asc::std::chrono::year_month_weekday::operator local_days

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

`asc::std::chrono::year_month_weekday::operator local_days`由`<asc/std/chrono>`提供，把年月星期换算为本地纪元天数精度的时间点。接口遵循对应C++ 标准设施的语义；ASC-STL的语言模式和调用位置以本页声明为准。

标准语义参考：[cppreference `chrono`](https://en.cppreference.com/w/cpp/header/chrono)。

## 函数原型

所属类型为[`year_month_weekday`](chrono_year_month_weekday.md)。

```cpp
[[nodiscard]] explicit constexpr operator local_days() const noexcept;
```

## 参数说明

无参数。

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `asc::std::chrono::local_days` | 该日期在本地日历时间线上的日精度时间点。转换不查询时区。 |

## 约束说明

- 换算按该月第一个同星期日期加整周平移得到，结果面向本地纪元。

## 调用示例

每条排程按顺序读取年、月、星期（周日为 0）、月内周次。将规则解析为从纪元起的日序号，用于按日分区。 输入 [2024, 2, 4, 5, 2025, 2, 5, 2, 2025, 11, 0, 1]，按行输出 [19782, 20133, 20394]。

```cpp
#include <asc/std/chrono>
#include <asc/std/cstddef>

__global__ void schedule_chrono_year_month_weekday_operator_local_days(const int* input, int* output, unsigned count)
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
    const auto dispatch = static_cast<asc::std::chrono::local_days>(rule);
    output[row] = static_cast<int>(dispatch.time_since_epoch().count());
}
```

## 关联API

- [本头文件的接口列表](asc_std_chrono.md)
