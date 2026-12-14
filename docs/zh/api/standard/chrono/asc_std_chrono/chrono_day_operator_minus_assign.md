# asc::std::chrono::day::`operator-=`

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

`asc::std::chrono::day::operator-=`按给定距离或操作数反向更新当前值。

标准语义参考：[cppreference `chrono`](https://en.cppreference.com/w/cpp/header/chrono)。

## 函数原型

所属类型：[`asc::std::chrono::day`](chrono_day.md)。

```cpp
// asc::std::chrono::day 类内的声明节选；模板形参和其他成员由所属类提供。
constexpr day& operator-=(const days& value) noexcept;
```

## 参数说明

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入 | 从当前日值减去的天数（days时长，计数单位为天）；差值超出0到255时存储值未指定。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `day &` | 返回更新后的当前对象引用，可继续进行赋值或复合操作。 |

## 约束说明

- 日历字段和计时值的运算可在Host与支持的AI Core编程模式使用；日期有效性由相应`ok()`成员判断。

## 调用示例

每条排程按顺序读取日。按一个日单位移动排程。输出移动后的字段。 输入 [29, 14, 2]，按行输出 [28, 13, 1]。

```cpp
#include <asc/std/chrono>
#include <asc/std/cstddef>

__global__ void schedule_chrono_day_operator_minus_assign(const int* input, int* output, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    const unsigned day = static_cast<unsigned>(input[row]);
    using Rule = asc::std::chrono::day;
    Rule rule{asc::std::chrono::day{day}};
    rule -= asc::std::chrono::days{1};
    output[row] = static_cast<int>(static_cast<unsigned>(rule));
}
```

## 关联API

- [`asc::std::chrono::day`](chrono_day.md)
- [本头文件的接口列表](asc_std_chrono.md)
