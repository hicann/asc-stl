# asc::std::chrono::year::`operator++`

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

`asc::std::chrono::year::operator++`使年份增加1。

标准语义参考：[cppreference `chrono`](https://en.cppreference.com/w/cpp/header/chrono)。

## 函数原型

所属类型：[`asc::std::chrono::year`](chrono_year.md)。

### 原型1

```cpp
// asc::std::chrono::year 类内的声明节选；模板形参和其他成员由所属类提供。
constexpr year& operator++() noexcept;
```

### 原型2

```cpp
// asc::std::chrono::year 类内的声明节选；模板形参和其他成员由所属类提供。
constexpr year operator++(int unused) noexcept;
```

## 参数说明

### 原型1的参数

无参数。

### 原型2的参数

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `unused` | 输入 | 用于区分后置形式的占位参数；通常写作`value++`，由语言自动传入0。 |

## 返回值说明

| 适用原型 | 返回值类型 | 含义 |
| --- | --- | --- |
| 原型1 | `year &` | 返回更新后的当前对象引用。 |
| 原型2 | `year` | 返回修改前对象的值副本。 |

## 约束说明

- 日历字段和计时值的运算可在Host与支持的AI Core编程模式使用；日期有效性由相应`ok()`成员判断。

## 调用示例

每条排程按顺序读取年。按一个年单位移动排程。先后置再前置，输出原值和两次移动后的值。 输入 [2024, 2025, 2025]，按行输出 [2024, 2026, 2025, 2027, 2025, 2027]。

```cpp
#include <asc/std/chrono>
#include <asc/std/cstddef>

__global__ void schedule_chrono_year_operator_increment(const int* input, int* output, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    const int year = input[row];
    using Rule = asc::std::chrono::year;
    Rule rule{asc::std::chrono::year{year}};
    const auto first = rule++;
    ++rule;
    output[2 * row + 1] = static_cast<int>(static_cast<int>(rule));
    output[2 * row] = static_cast<int>(static_cast<int>(first));
}
```

## 关联API

- [`asc::std::chrono::year`](chrono_year.md)
- [本头文件的接口列表](asc_std_chrono.md)
