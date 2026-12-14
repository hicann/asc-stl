# asc::std::chrono::year_month_weekday::year_month_weekday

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

`asc::std::chrono::year_month_weekday::year_month_weekday`按本页所列构造形态初始化`year_month_weekday`对象。

标准语义参考：[cppreference `chrono`](https://en.cppreference.com/w/cpp/header/chrono)。

## 函数原型

### 原型1

```cpp
constexpr year_month_weekday();
```

### 原型2

```cpp
constexpr year_month_weekday(const chrono::year& year_value, const chrono::month& month_value, const chrono::weekday_indexed& weekday_indexed_value) noexcept;
```

### 原型3

```cpp
explicit constexpr year_month_weekday(const local_days& value) noexcept;
```

### 原型4

```cpp
constexpr year_month_weekday(const sys_days& value) noexcept;
```

### 原型5

```cpp
constexpr year_month_weekday(const year_month_weekday& other);
```

### 原型6

```cpp
constexpr year_month_weekday(year_month_weekday&& other) noexcept;
```

## 参数说明

### 原型1的参数

无参数。

### 原型2的参数

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `year_value` | 输入 | 年份值，-32767到32767为有效范围，正数表示公元纪年。 |
| `month_value` | 输入 | 月份值，1到12表示一月至十二月。 |
| `weekday_indexed_value` | 输入 | 带序号的星期几（weekday_indexed），指定该月的第几个星期几。 |

### 原型3的参数

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入 | 以local_t标签保存的日精度本地时间点；仅按纪元计数换算，不查询或应用时区（local_days），换算为年、月与第几个星期几。 |

### 原型4的参数

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入 | 以系统时点天数表示的日期（sys_days），换算为年、月与第几个星期几。 |

### 原型5的参数

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `other` | 输入 | 用于复制构造的year_month_weekday对象。 |

### 原型6的参数

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `other` | 输入 | 用于移动构造的year_month_weekday对象；这些标量字段的隐式移动保持来源字段值。 |

## 返回值说明

无返回值。

## 约束说明

- 日历字段和计时值的运算可在Host与支持的AI Core编程模式使用；日期有效性由相应`ok()`成员判断。

## 调用示例

每条排程按顺序读取年、月、星期（周日为 0）、月内周次。将规则解析为从纪元起的日序号，用于按日分区。 输入 [2024, 2, 4, 5, 2025, 2, 5, 2, 2025, 11, 0, 1]，按行输出 [19782, 20133, 20394]。

```cpp
#include <asc/std/chrono>
#include <asc/std/cstddef>

__global__ void schedule_chrono_year_month_weekday_year_month_weekday(const int* input, int* output, unsigned count)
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
