# asc::dot_accumulate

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

在 initial 上累加打包点积。Bits=8 时取四对字节。Bits=16 时取 a 的两个半字和 b 的低或高两个字节，由 High 选择。Packed 的符号决定分量扩展方式，结果按 32 位回绕。

通过实验入口使用：将 `experimental/include` 放在 `include` 之前。

## 函数原型

```cpp
template<unsigned Bits, bool High, class Packed, class Acc>
Acc dot_accumulate(Packed a, Packed b, Acc initial) noexcept;
```

## 参数说明

| 参数 | 说明 |
| --- | --- |
| `Bits` | 取 8 或 16，指定从 `a` 提取的每个分量的位数。 |
| `High` | `Bits=16` 时，`false` 取 `b` 的低两个字节，`true` 取高两个字节。`Bits=8` 时两种取值等效。 |
| `Packed`, `a`, `b` | 两个打包的 32 位整数。按 `Packed` 的符号解释提取的分量。 |
| `Acc`, `initial` | 32 位整数累加器类型及其初值。 |

## 返回值说明

返回 `initial` 加各对分量乘积之和，保留低 32 位并按 `Acc` 类型解释。

## 约束说明

950 SIMT 线程中调用。Packed 和 Acc 均须为 32 位整数。

## 调用示例

```cpp
#include <asc/cmath>

__global__ void check(unsigned* out)
{
    out[threadIdx.x] = asc::dot_accumulate<8, false>(0x01020304u, 0x01010101u, 0u);
}
```

## 关联API

- [本头文件的接口列表](asc_cmath.md)
- [使用指南](../../../../guide/experimental/cmath.md)
