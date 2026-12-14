# asc::std::intmax_t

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

可包含 `<asc/std/cinttypes>` 或 `<asc/std/cstdint>`。

`asc::std::intmax_t` 可以表示目标上任何标准有符号整数类型的值。950PR 使用 `long`。

## 声明

当前目标编译器给出该类型的底层整数类型。

```cpp
namespace asc::std {
using intmax_t = __INTMAX_TYPE__;
}
```

## 约束说明

intmax_t 为有符号整数，避免执行无法用该类型表示的加、减、乘或商。

## 调用示例

### SIMT 编程：为带边界填充的采样生成索引

为一维信号的每个采样点添加有符号偏移，再把越界位置标为 −1，供下游填充。每个线程处理一个点，先把无符号点号转换成 `asc::std::intmax_t`，再加上 32 位有符号偏移。向左偏移产生的负索引可直接与 0 比较。输入 `offsets` 和输出 `source` 各容纳 `count` 个元素，使用一维网格覆盖所有点。

例如 `count = 4`、`offsets = [-1, -1, 1, 1]` 时，偏移后的位置为 `[-1, 0, 3, 4]`，输出为 `[-1, 0, 3, -1]`。

```cpp
#include <asc/std/cinttypes>

__global__ void shift_sample_indices(const int* offsets, asc::std::intmax_t* source, unsigned count)
{
    const auto i = static_cast<asc::std::uintmax_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const asc::std::intmax_t shifted = static_cast<asc::std::intmax_t>(i) + offsets[i];
    source[i] = (shifted >= 0 && shifted < count) ? shifted : -1;
}
```

## 关联API

- [本头文件的接口列表](asc_std_cinttypes.md)
