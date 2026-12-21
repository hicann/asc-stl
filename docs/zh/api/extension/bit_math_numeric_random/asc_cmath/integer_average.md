# asc::integer_average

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

计算两个同型整数的平均值。先累加半商，再按 R 修正余数，避免直接相加溢出。

通过实验入口使用：将 `experimental/include` 放在 `include` 之前。

## 函数原型

```cpp
template<rounding_mode R, class T> T integer_average(T a, T b) noexcept;
```

## 参数说明

| 参数 | 说明 |
| --- | --- |
| `T` | `T` 为 `signed char`、`short`、`int`、`long`、`long long` 或其对应的无符号类型。 |
| `a`, `b` | 同类型的两个输入整数。 |
| `R` | 编译期舍入方式，分别支持就近取偶、向零、向正无穷和向负无穷。 |

## 返回值说明

返回精确平均值按 `R` 舍入后的整数，类型为 `T`。

## 约束说明

950 SIMT 线程中调用。R 可取 nearest_even、toward_zero、toward_positive 或 toward_negative。

## 调用示例

```cpp
#include <asc/cmath>

__global__ void check(unsigned* out)
{
    out[threadIdx.x] = asc::integer_average<asc::rounding_mode::nearest_even>(5, 8);
}
```

## 关联API

- [本头文件的接口列表](asc_cmath.md)
- [使用指南](../../../../guide/experimental/cmath.md)
