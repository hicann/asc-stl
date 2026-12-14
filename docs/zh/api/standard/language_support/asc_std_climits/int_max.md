# INT_MAX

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

`INT_MAX` 给出目标平台 `int` 可表示的最大整数值。

## 声明

直接使用 `INT_MAX`，不带括号。在 950PR 上，表达式的类型为 `int`。

## 约束说明

检测范围时可直接与 `INT_MAX` 比较。有符号整数的运算结果必须在运算类型的范围内。

## 调用示例

### SIMT 编程：检查 32 位维度

使用覆盖全部 `count` 个输出的一维网格，每个有效线程写一个结果。为使用 32 位有符号维度的算子准备 shape。逐项检查 64 位无符号长度，小于等于 `INT_MAX` 时才转为 `int`，超出范围写错误标记 −1。输入 `[0,2147483647,2147483648]` 得到 `[0,2147483647,-1]`。

```cpp
#include <asc/std/climits>
#include <asc/std/cstdint>

__global__ void narrow_shape_sizes(const unsigned long long* sizes, int* dims, unsigned count)
{
    const auto i = static_cast<asc::std::uintmax_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const auto length = sizes[i];
    dims[i] = length <= static_cast<unsigned long long>(INT_MAX) ? static_cast<int>(length) : -1;
}
```

## 关联API

- [本头文件的接口列表](asc_std_climits.md)
