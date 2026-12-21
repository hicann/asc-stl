# asc::fast_divide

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

对两个 float 执行 x / y。当前实现使用浮点除法，未单独指定近似误差。

通过实验入口使用：将 `experimental/include` 放在 `include` 之前。

## 函数原型

```cpp
float fast_divide(float x, float y) noexcept;
```

## 参数说明

| 参数 | 说明 |
| --- | --- |
| `x` | 浮点被除数。 |
| `y` | 浮点除数。 |

## 返回值说明

返回 `float` 类型的 `x / y`。

## 约束说明

950 SIMT 线程中调用。

## 调用示例

```cpp
#include <asc/cmath>

__global__ void check(unsigned* out)
{
    out[threadIdx.x] = asc::fast_divide(9.0f, 3.0f) == 3.0f;
}
```

## 关联API

- [本头文件的接口列表](asc_cmath.md)
- [使用指南](../../../../guide/experimental/cmath.md)
