# asc::std::chrono::month_day::ok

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

`asc::std::chrono::month_day::ok`判断当前日历字段组合是否表示有效日期。

`month_day`组合月与日两个字段：月取值在`[1, 12]`、日在`[1, 31]`，且日不超过该月允许的最大天数时返回`true`，否则返回`false`。因不含年份，2月的日最大按29处理，4、6、9、11月最大为30，其余月份最大为31。

标准语义参考：[cppreference `chrono`](https://en.cppreference.com/w/cpp/header/chrono)。

## 函数原型

所属类型：[`asc::std::chrono::month_day`](chrono_month_day.md)。

```cpp
// asc::std::chrono::month_day 类内的声明节选；模板形参和其他成员由所属类提供。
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

每条排程按顺序读取月、日。在进入日历调度表前验证规则，合法写 1，非法写 0。 输入 [2, 29, 2, 14, 13, 2]，按行输出 [1, 1, 0]。

```cpp
#include <asc/std/chrono>
#include <asc/std/cstddef>

__global__ void schedule_chrono_month_day_ok(const int* input, int* output, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    const unsigned month = static_cast<unsigned>(input[2 * row]);
    const unsigned day = static_cast<unsigned>(input[2 * row + 1]);
    using Rule = asc::std::chrono::month_day;
    Rule rule{asc::std::chrono::month{month} / asc::std::chrono::day{day}};
    output[row] = rule.ok() ? 1 : 0;
}
```

## 关联API

- [`asc::std::chrono::month_day`](chrono_month_day.md)
- [本头文件的接口列表](asc_std_chrono.md)
