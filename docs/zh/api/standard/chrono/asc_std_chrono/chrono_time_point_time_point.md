# asc::std::chrono::time_point::time_point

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

`asc::std::chrono::time_point::time_point`按本页所列构造形态初始化`time_point`对象。

标准语义参考：[cppreference `chrono`](https://en.cppreference.com/w/cpp/header/chrono)。

## 函数原型

### 原型1

```cpp
constexpr time_point();
```

### 原型2

```cpp
explicit constexpr time_point(const duration& duration);
```

### 原型3

```cpp
template<class Duration2> constexpr time_point(const time_point<clock, Duration2>& duration);
```

## 参数说明

### 原型1的参数

无参数。

### 原型2的参数

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `duration` | 输入 | 提供“按本页所列构造形态初始化`time_point`对象”使用的对象引用；被引用对象须在调用期间有效。 |

### 原型3的参数

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `Duration2` | 来源time_point的duration类型；须能转换为目标时长类型。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `duration` | 输入 | 提供“按本页所列构造形态初始化`time_point`对象”使用的对象引用；被引用对象须在调用期间有效。 |

## 返回值说明

无返回值。

## 约束说明

- 支持用户定义时钟、值运算以及六个显式关系运算符。

## 调用示例

输入为 Host 提供的距纪元毫秒数。将时间点序列化成窗口边界。 输入 [1500, 2500, -1500]，按行输出 [1500, 2500, -1500]。

```cpp
#include <asc/std/chrono>
#include <asc/std/cstddef>

__global__ void schedule_chrono_time_point_time_point(const long long* input, long long* output, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    using Stamp = asc::std::chrono::time_point<asc::std::chrono::system_clock, asc::std::chrono::milliseconds>;
    Stamp edge{asc::std::chrono::milliseconds{input[row]}};
    const Stamp epoch{};
    output[row] = static_cast<long long>((edge - epoch).count());
}
```

## 关联API

- [本头文件的接口列表](asc_std_chrono.md)
