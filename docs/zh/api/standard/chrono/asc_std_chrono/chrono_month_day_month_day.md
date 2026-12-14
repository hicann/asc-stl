# asc::std::chrono::month_day::month_day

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

`asc::std::chrono::month_day::month_day`按本页所列构造形态初始化`month_day`对象。

标准语义参考：[cppreference `chrono`](https://en.cppreference.com/w/cpp/header/chrono)。

## 函数原型

### 原型1

```cpp
constexpr month_day();
```

### 原型2

```cpp
constexpr month_day(const chrono::month& month_value, const chrono::day& day_value) noexcept;
```

### 原型3

```cpp
constexpr month_day(const month_day& month_value);
```

### 原型4

```cpp
constexpr month_day(month_day&& month_value);
```

## 参数说明

### 原型1的参数

无参数。

### 原型2的参数

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `month_value` | 输入 | 月份值，1到12表示一月至十二月；0与13到255亦可保存，但ok()判为false。 |
| `day_value` | 输入 | 日值，1到31表示有效日；0与32到255亦可保存，但ok()判为false。 |

### 原型3的参数

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `month_value` | 输入 | 用于复制构造的month_day对象。 |

### 原型4的参数

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `month_value` | 输入 | 用于移动构造的month_day对象；这些标量字段的隐式移动保持来源字段值。 |

## 返回值说明

无返回值。

## 约束说明

- 日历字段和计时值的运算可在Host与支持的AI Core编程模式使用；日期有效性由相应`ok()`成员判断。

## 调用示例

每条排程按顺序读取月、日。取排程的月内日期作为路由字段。 输入 [2, 29, 2, 14, 11, 2]，按行输出 [29, 14, 2]。

```cpp
#include <asc/std/chrono>
#include <asc/std/cstddef>

__global__ void schedule_chrono_month_day_month_day(const int* input, int* output, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    const unsigned month = static_cast<unsigned>(input[2 * row]);
    const unsigned day = static_cast<unsigned>(input[2 * row + 1]);
    using Rule = asc::std::chrono::month_day;
    Rule rule{asc::std::chrono::month{month} / asc::std::chrono::day{day}};
    output[row] = static_cast<int>(static_cast<unsigned>(rule.day()));
}
```

## 关联API

- [本头文件的接口列表](asc_std_chrono.md)
