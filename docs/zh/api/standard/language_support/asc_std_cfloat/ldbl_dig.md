# LDBL_DIG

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

`LDBL_DIG` 给出 `long double` 能保证保留的十进制有效位数。将有效位数不超过该值的十进制数转换为 long double 再转回，在正规数范围和正确舍入下可以恢复原有数字。 本例只读取目标格式参数，无需在设备上执行该类型的运行时算术。

## 声明

直接使用 `LDBL_DIG`，不带括号。在 950PR 上，表达式的类型为 `int`。

## 约束说明

这里的数值取决于目标浮点格式。

## 调用示例

### SIMT 编程：筛选可保留的十进制精度

算子导入十进制量化参数前，逐条检查元数据中的有效位数是否在 1 到 LDBL_DIG 之间。此范围保证在数值处于目标格式的正常范围时，以 long double 为中间表示可以恢复这些十进制有效位。 在本次 950PR 配置下，输入 `[0, 14, 15, 16]` 得到 `[0, 1, 1, 0]`。

```cpp
#include <asc/std/cfloat>

__global__ void check_ldbl_dig(const int* significant_digits, int* result, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    result[i] = significant_digits[i] >= 1 && significant_digits[i] <= LDBL_DIG;
}
```

## 关联API

- [本头文件的接口列表](asc_std_cfloat.md)
