# asc::std::chrono::day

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

`asc::std::chrono::day`保存月内日字段，1到31为有效值；它不记录月份或年份，因此单独的29日不判断闰年。

标准语义参考：[cppreference `chrono`](https://en.cppreference.com/w/cpp/header/chrono)。

## 声明

```cpp
namespace asc::std::chrono {
class day;
} // namespace asc::std::chrono
```

## 约束说明

- 日历字段和计时值的运算可在Host与支持的AI Core编程模式使用；日期有效性由相应`ok()`成员判断。

## 调用示例

每条排程按顺序读取日。取排程的月内日期作为路由字段。 输入 [29, 14, 2]，按行输出 [29, 14, 2]。

```cpp
#include <asc/std/chrono>
#include <asc/std/cstddef>

__global__ void schedule_chrono_day(const int* input, int* output, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    const unsigned day = static_cast<unsigned>(input[row]);
    using Rule = asc::std::chrono::day;
    Rule rule{asc::std::chrono::day{day}};
    output[row] = static_cast<int>(static_cast<unsigned>(rule));
}
```

## 关联API

- [本头文件的接口列表](asc_std_chrono.md)
