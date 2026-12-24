# asc::fixed_divisor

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

保存无符号正除数和预计算的倒数参数，供同一线程反复求商和余数。

通过实验入口使用：将 `experimental/include` 放在 `include` 之前。

## 声明

```cpp
template<class UInt> class fixed_divisor;
```

## 参数说明

| 参数 | 说明 |
| --- | --- |
| `UInt` | 无符号标准整数类型，例如 `unsigned`。 |

## 类型说明

用正除数[构造对象](fixed_divisor_fixed_divisor.md)，再把该对象传给 `divide_by` 或 `remainder_by`。

## 约束说明

950 SIMT 线程中调用。UInt 是标准无符号整数类型，除数须大于零。

构造时除数必须非零。定义 `asc_stl_lib_enable_device_assertions` 可启用设备检查。

## 调用示例

```cpp
#include <asc/cmath>

__global__ void check(unsigned* out)
{
    asc::fixed_divisor<unsigned> divisor(7);
    out[threadIdx.x] = asc::divide_by(30u, divisor);
}
```

## 关联API

- [本头文件的接口列表](asc_cmath.md)
- [使用指南](../../../../guide/experimental/cmath.md)
