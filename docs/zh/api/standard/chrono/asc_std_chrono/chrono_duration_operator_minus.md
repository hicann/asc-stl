# asc::std::chrono::duration::`operator-`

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

`asc::std::chrono::duration::operator-`按该类型定义的减法或位移规则产生新值。

标准语义参考：[cppreference `chrono`](https://en.cppreference.com/w/cpp/header/chrono)。

## 函数原型

所属类型：[`asc::std::chrono::duration`](chrono_duration.md)。

```cpp
// asc::std::chrono::duration 类内的声明节选；模板形参和其他成员由所属类提供。
constexpr common_type_t<duration<Rep, Period>> operator-() const;
```

## 参数说明

无参数。

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `common_type_t<duration<Rep, Period>>` | 返回按对应日历或时长算术规则产生的新值。 |

## 约束说明

- 提供值运算以及六个显式关系运算符。
- 开启断言时，整型计数的相反数必须能用原类型表示。

## 调用示例

每条记录读取一个已知毫秒数。按输出时间轴方向写出有符号偏移量。 输入 [1500, 2500, -1500]，按行输出 [-1500, -2500, 1500]。

```cpp
#include <asc/std/chrono>
#include <asc/std/cstddef>

__global__ void schedule_chrono_duration_operator_minus(const int* input, int* output, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    using Window = asc::std::chrono::milliseconds;
    Window ticks{input[row]};
    output[row] = static_cast<int>((-ticks).count());
}
```

## 关联API

- [`asc::std::chrono::duration`](chrono_duration.md)
- [本头文件的接口列表](asc_std_chrono.md)
