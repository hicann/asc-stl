# asc::std::chrono::month::`operator--`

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

`asc::std::chrono::month::operator--`对月份执行递减：月份值在1月至12月之间循环后退，1月递减后得到12月；前置版本将月份减一并返回自身的引用，后置版本同样将月份减一，但返回修改前的月份值副本。

标准语义参考：[cppreference `chrono`](https://en.cppreference.com/w/cpp/header/chrono)。

## 函数原型

所属类型：[`asc::std::chrono::month`](chrono_month.md)。

### 原型1

```cpp
// asc::std::chrono::month 类内的声明节选；模板形参和其他成员由所属类提供。
constexpr month& operator--() noexcept;
```

### 原型2

```cpp
// asc::std::chrono::month 类内的声明节选；模板形参和其他成员由所属类提供。
constexpr month operator--(int unused) noexcept;
```

## 参数说明

### 原型1的参数

无参数。

### 原型2的参数

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `unused` | 输入 | 用于区分后置自增或后置自减形式的占位参数；调用时写作整数0。 |

## 返回值说明

| 适用原型 | 返回值类型 | 含义 |
| --- | --- | --- |
| 原型1 | `month &` | 返回自减后月份对象的引用。 |
| 原型2 | `month` | 返回修改前的月份值副本。 |

## 约束说明

- 日历字段和计时值的运算可在Host与支持的AI Core编程模式使用；日期有效性由相应`ok()`成员判断。

## 调用示例

每条排程按顺序读取月。按一个月单位移动排程。先后置再前置，输出原值和两次移动后的值。 输入 [2, 2, 11]，按行输出 [2, 12, 2, 12, 11, 9]。

```cpp
#include <asc/std/chrono>
#include <asc/std/cstddef>

__global__ void schedule_chrono_month_operator_decrement(const int* input, int* output, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    const unsigned month = static_cast<unsigned>(input[row]);
    using Rule = asc::std::chrono::month;
    Rule rule{asc::std::chrono::month{month}};
    const auto first = rule--;
    --rule;
    output[2 * row + 1] = static_cast<int>(static_cast<unsigned>(rule));
    output[2 * row] = static_cast<int>(static_cast<unsigned>(first));
}
```

## 关联API

- [`asc::std::chrono::month`](chrono_month.md)
- [本头文件的接口列表](asc_std_chrono.md)
