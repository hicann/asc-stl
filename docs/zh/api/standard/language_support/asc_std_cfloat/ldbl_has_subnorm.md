# LDBL_HAS_SUBNORM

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

`LDBL_HAS_SUBNORM` 指示 `long double` 是否支持次正规数，即介于零与最小正正规值之间的正数及其相反数。1 表示支持，0 表示不支持，−1 表示无法确定。设备指令对次正规输入的处理还取决于该指令的算术规则。 本例只读取目标格式参数，无需在设备上执行该类型的运行时算术。

## 声明

直接使用 `LDBL_HAS_SUBNORM`，不带括号。在 950PR 上，表达式的类型为 `int`。

## 约束说明

这里的数值取决于目标浮点格式。

## 调用示例

### SIMT 编程：识别查找表中的次正规条目

输入是清除符号位的有限 IEEE 754 编码。仅在格式明确支持次正规数时，将介于零与最小正规编码之间的条目标为 1。此掩码用于数据导入，不依赖乘除指令对次正规数的行为。 此内核只接受目标 long double 与 binary64 精度和指数范围一致的配置。 在本次 950PR 配置下，输入 `[0x0, 0x1, 0xfffffffffffff, 0x10000000000000, 0x10000000000001]` 得到 `[0, 1, 1, 0, 0]`。

```cpp
#include <asc/std/cfloat>
#include <asc/std/bit>

__global__ void check_ldbl_has_subnorm(const unsigned long long* magnitude_bits, int* result, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    static_assert(LDBL_MANT_DIG == DBL_MANT_DIG && LDBL_MAX_EXP == DBL_MAX_EXP &&
                  LDBL_MIN_EXP == DBL_MIN_EXP);
    constexpr double boundary = static_cast<double>(LDBL_MIN);
    constexpr auto encoding = asc::std::bit_cast<unsigned long long>(boundary);
    result[i] = LDBL_HAS_SUBNORM == 1 && magnitude_bits[i] > 0 && magnitude_bits[i] < encoding;
}
```

## 关联API

- [本头文件的接口列表](asc_std_cfloat.md)
