# asc::std::chrono::year_month_weekday::ok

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

`asc::std::chrono::year_month_weekday::ok`判断当前日历字段组合是否表示有效日期。

`year_month_weekday`组合年、月与"第n个星期几"：年取值在`[-32767, 32767]`、月取值在`[1, 12]`，星期取值在`[0, 6]`（0表示星期日、6表示星期六）且序号取值在`[1, 5]`，全部满足时返回`true`，否则返回`false`；当序号为5时，还要求该月内确实存在第5个该星期几（即对应日期不超过该月最后一天）。

标准语义参考：[cppreference `chrono`](https://en.cppreference.com/w/cpp/header/chrono)。

## 函数原型

所属类型：[`asc::std::chrono::year_month_weekday`](chrono_year_month_weekday.md)。

```cpp
// asc::std::chrono::year_month_weekday 类内的声明节选；模板形参和其他成员由所属类提供。
[[nodiscard]] constexpr bool ok() const noexcept;
```

## 参数说明

无参数。

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `bool` | 条件成立时返回`true`，否则返回`false`。 |

## 约束说明

- 日历字段和计时值的运算可在Host与支持的AI Core编程模式使用；日期有效性由相应`ok()`成员判断。

## 调用示例

每条排程按顺序读取年、月、星期（周日为 0）、月内周次。在进入日历调度表前验证规则，合法写 1，非法写 0。 输入 [2024, 2, 4, 5, 2025, 2, 5, 2, 2025, 13, 8, 1]，按行输出 [1, 1, 0]。

```cpp
#include <asc/std/chrono>
#include <asc/std/cstddef>

__global__ void schedule_chrono_year_month_weekday_ok(const int* input, int* output, unsigned count)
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
    output[row] = rule.ok() ? 1 : 0;
}
```

## 关联API

- [`asc::std::chrono::year_month_weekday`](chrono_year_month_weekday.md)
- [本头文件的接口列表](asc_std_chrono.md)
