# asc::std::chrono::year_month_day_last::day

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

`asc::std::chrono::year_month_day_last::day`返回当前日历组合中的日字段。

标准语义参考：[cppreference `chrono`](https://en.cppreference.com/w/cpp/header/chrono)。

## 函数原型

所属类型：[`asc::std::chrono::year_month_day_last`](chrono_year_month_day_last.md)。

```cpp
// asc::std::chrono::year_month_day_last 类内的声明节选；模板形参和其他成员由所属类提供。
[[nodiscard]] constexpr chrono::day day() const noexcept;
```

## 参数说明

无参数。

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `chrono::day` | 返回当前日历组合中的日字段。 |

## 约束说明

- 日历字段和计时值的运算可在Host与支持的AI Core编程模式使用；日期有效性由相应`ok()`成员判断。
- 调用月末日查询或依赖该查询的转换前，月字段必须在1到12之间；完整有效性可由来源对象的ok()检查。无效月份不得用于月长表查询。

## 调用示例

每条排程按顺序读取年、月。取排程的月内日期作为路由字段。 输入 [2024, 2, 2025, 2, 2025, 11]，按行输出 [29, 28, 30]。

```cpp
#include <asc/std/chrono>
#include <asc/std/cstddef>

__global__ void schedule_chrono_year_month_day_last_day(const int* input, int* output, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    const int year = input[2 * row];
    const unsigned month = static_cast<unsigned>(input[2 * row + 1]);
    using Rule = asc::std::chrono::year_month_day_last;
    Rule rule{asc::std::chrono::year{year} / asc::std::chrono::month{month} / asc::std::chrono::last};
    output[row] = static_cast<int>(static_cast<unsigned>(rule.day()));
}
```

## 关联API

- [`asc::std::chrono::year_month_day_last`](chrono_year_month_day_last.md)
- [本头文件的接口列表](asc_std_chrono.md)
