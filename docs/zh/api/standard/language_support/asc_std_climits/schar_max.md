# SCHAR_MAX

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

头文件为 `<asc/std/climits>`。

`SCHAR_MAX` 给出目标平台 `signed char` 可表示的最大整数值。

## 声明

直接使用 `SCHAR_MAX`，不带括号。在 950PR 上，表达式的类型为 `int`。

## 约束说明

检测范围时可直接与 `SCHAR_MAX` 比较。有符号整数的运算结果必须在运算类型的范围内。

## 调用示例

### SIMT 编程：量化正向峰值

使用覆盖全部 `count` 个输出的一维网格，每个有效线程写一个结果。为 int8 激活值量化整数峰值。输入 `peaks` 已完成缩放和取整，只需把负数置零并将正数限幅到 `SCHAR_MAX`，每项写入一个 `signed char`。输入 `[-3,0,127,140]` 得到 `[0,0,127,127]`。

```cpp
#include <asc/std/climits>
#include <asc/std/cstdint>
#include <asc/std/algorithm>

__global__ void quantize_positive_peaks(const int* peaks, signed char* quantized, unsigned count)
{
    const auto i = static_cast<asc::std::uintmax_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int clipped = asc::std::clamp(peaks[i], 0, int(SCHAR_MAX));
    quantized[i] = static_cast<signed char>(clipped);
}
```

## 关联API

- [本头文件的接口列表](asc_std_climits.md)
