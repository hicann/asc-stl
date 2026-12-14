# asc::std::chrono::time_point::`operator-=`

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

`asc::std::chrono::time_point::operator-=`按给定距离或操作数反向更新当前值。

标准语义参考：[cppreference `chrono`](https://en.cppreference.com/w/cpp/header/chrono)。

## 函数原型

所属类型：[`asc::std::chrono::time_point`](chrono_time_point.md)。

```cpp
// asc::std::chrono::time_point 类内的声明节选；模板形参和其他成员由所属类提供。
constexpr time_point<Clock, Duration>& operator-=(const duration& value);
```

## 参数说明

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入 | 从当前时间点减去的时长；计时单位由其period决定，结果仍以同一Clock为基准。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `time_point<Clock, Duration> &` | 返回更新后的当前对象引用，可继续进行赋值或复合操作。 |

## 约束说明

- 支持用户定义时钟、值运算以及六个显式关系运算符。

## 调用示例

输入为 Host 提供的距纪元毫秒数。将边界平移 250 毫秒。 输入 [1500, 2500, -1500]，按行输出 [1250, 2250, -1750]。

```cpp
#include <asc/std/chrono>
#include <asc/std/cstddef>

__global__ void schedule_chrono_time_point_operator_minus_assign(const long long* input, long long* output, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    using Stamp = asc::std::chrono::time_point<asc::std::chrono::system_clock, asc::std::chrono::milliseconds>;
    Stamp edge{asc::std::chrono::milliseconds{input[row]}};
    edge -= Stamp::duration{250};
    output[row] = static_cast<long long>(edge.time_since_epoch().count());
}
```

## 关联API

- [`asc::std::chrono::time_point`](chrono_time_point.md)
- [本头文件的接口列表](asc_std_chrono.md)
