# LDBL_MIN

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

`LDBL_MIN` 给出 `long double` 的最小正正规值。包括次正规数在内的最小正值见 `LDBL_TRUE_MIN`。此处使用目标编译器的格式信息，查询该常量无需在设备上执行相应类型的运行时算术。

## 声明

直接使用 `LDBL_MIN`，不带括号。在 950PR 上，表达式的类型为 `long double`。

## 约束说明

比较阈值取自目标浮点格式。位编码输入的布局见下方示例。

## 调用示例

### SIMT 编程：筛选可作正规分母的幅值

输入是已排除非有限值并清除符号位的 IEEE 754 幅值编码。每个线程判断分母能否以正规数表示。零及次正规分母进入另外的归一化路径。 此内核只接受目标 long double 与 binary64 精度和指数范围一致的配置。 在本次 950PR 配置下，输入 `[0x0, 0x1, 0xfffffffffffff, 0x10000000000000, 0x10000000000001]` 得到 `[0, 0, 0, 1, 1]`。

```cpp
#include <asc/std/cfloat>
#include <asc/std/bit>

__global__ void check_ldbl_min(const unsigned long long* magnitude_bits, int* result, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    static_assert(LDBL_MANT_DIG == DBL_MANT_DIG && LDBL_MAX_EXP == DBL_MAX_EXP &&
                  LDBL_MIN_EXP == DBL_MIN_EXP);
    constexpr double boundary = static_cast<double>(LDBL_MIN);
    constexpr auto encoding = asc::std::bit_cast<unsigned long long>(boundary);
    result[i] = magnitude_bits[i] >= encoding;
}
```

## 关联API

- [本头文件的接口列表](asc_std_cfloat.md)
