# asc::std::chrono::hh_mm_ss::to_duration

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

`asc::std::chrono::hh_mm_ss::to_duration`把当前时间字段组合为时长值。

标准语义参考：[cppreference `chrono`](https://en.cppreference.com/w/cpp/header/chrono)。

## 函数原型

所属类型：[`asc::std::chrono::hh_mm_ss`](chrono_hh_mm_ss.md)。

```cpp
// asc::std::chrono::hh_mm_ss 类内的声明节选；模板形参和其他成员由所属类提供。
[[nodiscard]] constexpr precision to_duration() const noexcept;
```

## 参数说明

无参数。

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `precision` | 按记录的符号组合小时、分钟、秒与小数秒，返回precision精度的总时长。 |

## 约束说明

- 日历字段和计时值的运算可在Host与支持的AI Core编程模式使用；日期有效性由相应`ok()`成员判断。

## 调用示例

每条记录读取一个已知毫秒数。将拆分出的时分秒还原为带符号的毫秒数。 输入 [3661234, -2500, 0]，按行输出 [3661234, -2500, 0]。

```cpp
#include <asc/std/chrono>
#include <asc/std/cstddef>

__global__ void schedule_chrono_hh_mm_ss_to_duration(const int* input, int* output, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    using Parts = asc::std::chrono::hh_mm_ss<asc::std::chrono::milliseconds>;
    const Parts parts{asc::std::chrono::milliseconds{input[row]}};
    const Parts::precision interval = parts.to_duration();
    output[row] = static_cast<int>(interval.count());
}
```

## 关联API

- [`asc::std::chrono::hh_mm_ss`](chrono_hh_mm_ss.md)
- [本头文件的接口列表](asc_std_chrono.md)
