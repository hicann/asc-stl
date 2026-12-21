# asc::remainder_by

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

返回 value 除以已保存除数的余数，即从 value 减去商和除数的乘积。

通过实验入口使用：将 `experimental/include` 放在 `include` 之前。

## 函数原型

```cpp
template<class UInt> UInt remainder_by(UInt value, const fixed_divisor<UInt>& divisor) noexcept;
```

## 参数说明

| 参数 | 说明 |
| --- | --- |
| `UInt` | 无符号标准整数类型，例如 `unsigned`。 |
| `value` | 输入被除数，类型与构造对象时的 `UInt` 相同。 |
| `divisor` | 只读引用，指向用正除数预先构造的对象。 |

## 返回值说明

返回余数，范围从零到原除数减一，类型为 `UInt`。

## 约束说明

950 SIMT 线程中调用。UInt 是标准无符号整数类型，除数须大于零。

## 调用示例

```cpp
#include <asc/cmath>

__global__ void check(unsigned* out)
{
    asc::fixed_divisor<unsigned> divisor(7);
    out[threadIdx.x] = asc::remainder_by(30u, divisor);
}
```

## 关联API

- [本头文件的接口列表](asc_cmath.md)
- [使用指南](../../../../guide/experimental/cmath.md)
