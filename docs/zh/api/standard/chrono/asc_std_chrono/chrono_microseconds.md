# asc::std::chrono::microseconds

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

`asc::std::chrono::microseconds`是每tick为百万分之一秒的整数计数时长，可与其它`duration`换算。

标准语义参考：[cppreference `chrono`](https://en.cppreference.com/w/cpp/header/chrono)。

## 声明

```cpp
namespace asc::std::chrono {
using microseconds = duration<long long, micro>;
} // namespace asc::std::chrono
```

## 约束说明

- 提供值运算以及六个显式关系运算符。

## 调用示例

每条记录给出单批在 microseconds 单位下的长度，计算两个相同批次的总量，输出仍使用相同单位。 输入 [1, 3, 6]，按行输出 [2, 6, 12]。

```cpp
#include <asc/std/chrono>
#include <asc/std/cstddef>

__global__ void schedule_chrono_microseconds(const int* input, int* output, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    const asc::std::chrono::microseconds batch{input[row]};
    const auto forecast = batch * 2;
    output[row] = static_cast<int>(forecast.count());
}
```

## 关联API

- [本头文件的接口列表](asc_std_chrono.md)
