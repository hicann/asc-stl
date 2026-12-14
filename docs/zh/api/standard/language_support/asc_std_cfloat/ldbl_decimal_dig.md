# LDBL_DECIMAL_DIG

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

`LDBL_DECIMAL_DIG` 给出 `long double` 值写成十进制、再读回原值所需的有效数字位数。可用它选择浮点数文本序列化的输出精度。 本例只读取目标格式参数，无需在设备上执行该类型的运行时算术。

## 声明

直接使用 `LDBL_DECIMAL_DIG`，不带括号。在 950PR 上，表达式的类型为 `int`。

## 约束说明

这里的数值取决于目标浮点格式。

## 调用示例

### SIMT 编程：检查校准值的导出精度

需要从十进制记录恢复原始校准系数。每个线程检查一个导出配置的有效位数是否至少为 LDBL_DECIMAL_DIG。在正确舍入的文本转换中，这是往返保留所有long double 值所需的充分精度。 在本次 950PR 配置下，输入 `[-1, 16, 17, 19]` 得到 `[0, 0, 1, 1]`。

```cpp
#include <asc/std/cfloat>

__global__ void check_ldbl_decimal_dig(const int* export_precision, int* result, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    result[i] = export_precision[i] >= LDBL_DECIMAL_DIG;
}
```

## 关联API

- [本头文件的接口列表](asc_std_cfloat.md)
