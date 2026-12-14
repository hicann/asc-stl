# USHRT_MAX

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

头文件路径为：`<asc/std/climits>`。

`USHRT_MAX` 给出 `unsigned short` 可表示的最大整数值。

标准语义参考：[cppreference `climits`](https://en.cppreference.com/w/cpp/header/climits)。

## 声明

直接使用 `USHRT_MAX`，不带括号。在 950PR 上，表达式的类型为 `int`。

## 约束说明

转换到无符号类型时，结果按该类型的取值个数取模。把最大值加一再转回该类型会得到零。

## 调用示例

### SIMT 编程：编码直方图桶号

使用覆盖全部 `count` 个输出的一维网格，每个有效线程写一个结果。输出直方图的桶编号占 16 位，本格式保留 `USHRT_MAX` 表示缺失或不能编码的桶。输入 `[0,42,65534,65535,70000]` 得到 `[0,42,65534,65535,65535]`。

```cpp
#include <asc/std/climits>
#include <asc/std/cstdint>

__global__ void encode_bin_ids(const unsigned* bins, unsigned short* encoded, unsigned count)
{
    const auto i = static_cast<asc::std::uintmax_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const auto bin = bins[i];
    encoded[i] = bin < USHRT_MAX ? static_cast<unsigned short>(bin) : USHRT_MAX;
}
```

## 关联API

- [本头文件的接口列表](asc_std_climits.md)
