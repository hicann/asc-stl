# asc::std::chrono::year_month_weekday_last::`operator-=`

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

`asc::std::chrono::year_month_weekday_last::operator-=`按给定距离或操作数反向更新当前值。

标准语义参考：[cppreference `chrono`](https://en.cppreference.com/w/cpp/header/chrono)。

## 函数原型

所属类型：[`asc::std::chrono::year_month_weekday_last`](chrono_year_month_weekday_last.md)。

### 原型1

```cpp
// asc::std::chrono::year_month_weekday_last 类内的声明节选；模板形参和其他成员由所属类提供。
constexpr year_month_weekday_last& operator-=(const months& offset) noexcept;
```

### 原型2

```cpp
// asc::std::chrono::year_month_weekday_last 类内的声明节选；模板形参和其他成员由所属类提供。
constexpr year_month_weekday_last& operator-=(const years& offset) noexcept;
```

## 参数说明

### 原型1的参数

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `offset` | 输入 | 待减去的有符号月数；负值等价于向后加月。 |

### 原型2的参数

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `offset` | 输入 | 待减去的有符号年数，单位为年；月份不变。 |

## 返回值说明

| 适用原型 | 返回值类型 | 含义 |
| --- | --- | --- |
| 原型1 | `year_month_weekday_last &` | 返回更新后的当前对象引用，可继续进行赋值或复合操作。 |
| 原型2 | `year_month_weekday_last &` | 返回更新后的当前对象引用，可继续进行赋值或复合操作。 |

## 约束说明

- 保留星期及其序号或月末标记；第5个同星期日期可能不在结果月份内，须用ok()检查。
- 运算及中间值必须可表示。

## 调用示例

每条排程按顺序读取年、月、星期（周日为 0）。按一个月单位移动排程。输出移动后的字段。 输入 [2024, 2, 4, 2025, 2, 5, 2025, 11, 0]，按行输出 [1, 1, 10]。

```cpp
#include <asc/std/chrono>
#include <asc/std/cstddef>

__global__ void schedule_chrono_year_month_weekday_last_operator_minus_assign(const int* input, int* output, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    const int year = input[3 * row];
    const unsigned month = static_cast<unsigned>(input[3 * row + 1]);
    const unsigned weekday = static_cast<unsigned>(input[3 * row + 2]);
    using Rule = asc::std::chrono::year_month_weekday_last;
    Rule rule{asc::std::chrono::year{year} / asc::std::chrono::month{month} / asc::std::chrono::weekday{weekday}[asc::std::chrono::last]};
    rule -= asc::std::chrono::months{1};
    output[row] = static_cast<int>(static_cast<unsigned>(rule.month()));
}
```

## 关联API

- [`asc::std::chrono::year_month_weekday_last`](chrono_year_month_weekday_last.md)
- [本头文件的接口列表](asc_std_chrono.md)
