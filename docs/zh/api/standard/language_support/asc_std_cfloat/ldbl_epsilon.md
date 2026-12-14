# LDBL_EPSILON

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

`LDBL_EPSILON` 给出 `long double` 在 1 处的间距，即 1 与下一个比 1 大的可表示值之间的差。在其他数量级，相邻浮点值的间距可能不同。此处使用目标编译器的格式信息，查询该常量无需在设备上执行相应类型的运行时算术。

## 声明

直接使用 `LDBL_EPSILON`，不带括号。在 950PR 上，表达式的类型为 `long double`。

## 约束说明

比较阈值取自目标浮点格式。位编码输入的布局见下方示例。

## 调用示例

### SIMT 编程：筛选单位尺度上的校准残差

输入是有限且非负的归一化残差，使用 IEEE 754 位编码传输。把残差与 1 到下一个可表示数的间距比较并输出收敛掩码。这里的尺度为 1。 此内核只接受目标 long double 与 binary64 精度和指数范围一致的配置。 在本次 950PR 配置下，输入 `[0x0, 0x3cafffffffffffff, 0x3cb0000000000000, 0x3cb0000000000001, 0x10000000000000]` 得到 `[1, 1, 1, 0, 1]`。

```cpp
#include <asc/std/cfloat>
#include <asc/std/bit>

__global__ void check_ldbl_epsilon(const unsigned long long* magnitude_bits, int* result, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    static_assert(LDBL_MANT_DIG == DBL_MANT_DIG && LDBL_MAX_EXP == DBL_MAX_EXP &&
                  LDBL_MIN_EXP == DBL_MIN_EXP);
    constexpr double boundary = static_cast<double>(LDBL_EPSILON);
    constexpr auto encoding = asc::std::bit_cast<unsigned long long>(boundary);
    result[i] = magnitude_bits[i] <= encoding;
}
```

## 关联API

- [本头文件的接口列表](asc_std_cfloat.md)
