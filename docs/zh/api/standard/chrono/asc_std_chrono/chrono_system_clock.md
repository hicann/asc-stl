# asc::std::chrono::system_clock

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

`asc::std::chrono::system_clock`提供系统时间点的类型标签、纳秒精度及`is_steady=false`；当前类型不提供now、`to_time_t`或`from_time_t`。

标准语义参考：[cppreference `chrono`](https://en.cppreference.com/w/cpp/header/chrono)。

## 声明

```cpp
namespace asc::std::chrono {
class system_clock;
} // namespace asc::std::chrono
```

## 约束说明

- 日历字段和计时值的运算可在Host与支持的AI Core编程模式使用；日期有效性由相应`ok()`成员判断。
- 本类型提供时间点、计时单位和相关类型别名；可调用的时钟操作以对应成员说明为准。

- 此头文件提供 `system_clock::time_point`、纳秒刻度与 `is_steady`。要在算子中处理系统时间，先在 Host 采集时间戳，再把刻度传给 Kernel。

## 调用示例

输入为 Host 已采集的系统时间戳（纳秒）。在设备上将刻度封装为时间点，记录距纪元的刻度数。 输入 [0, 1709164800000000345, -1]，按行输出 [0, 1709164800000000345, -1]。

```cpp
#include <asc/std/chrono>
#include <asc/std/cstddef>

__global__ void schedule_chrono_system_clock(const long long* input, long long* output, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    using Clock = asc::std::chrono::system_clock;
    const Clock::rep raw = input[row];
    const Clock::time_point report{Clock::duration{raw}};
    output[row] = static_cast<long long>(report.time_since_epoch().count());
}
```

## 关联API

- [本头文件的接口列表](asc_std_chrono.md)
