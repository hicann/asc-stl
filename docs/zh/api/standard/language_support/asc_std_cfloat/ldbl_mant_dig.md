# LDBL_MANT_DIG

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

头文件为 `<asc/std/cfloat>`。

`LDBL_MANT_DIG` 给出 `long double` 有效数字的位数，包含最高有效位。在基数为 2 的目标上，单位是二进制位。 本例只读取目标格式参数，无需在设备上执行该类型的运行时算术。

## 声明

直接使用 `LDBL_MANT_DIG`，不带括号。在 950PR 上，表达式的类型为 `int`。

## 约束说明

这里的数值取决于目标浮点格式。

## 调用示例

### SIMT 编程：选择可精确表示计数的通道

元数据给出每个非负整数计数器使用的位数。对于二进制格式，位数不超过 LDBL_MANT_DIG 时，该位宽的所有整数都能精确转换为 long double。输出掩码供后续归一化选择计数类型。 在本次 950PR 配置下，输入 `[0, 52, 53, 54]` 得到 `[0, 1, 1, 0]`。

```cpp
#include <asc/std/cfloat>

__global__ void check_ldbl_mant_dig(const int* counter_bits, int* result, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    result[i] = FLT_RADIX == 2 && counter_bits[i] >= 1 && counter_bits[i] <= LDBL_MANT_DIG;
}
```

## 关联API

- [本头文件的接口列表](asc_std_cfloat.md)
