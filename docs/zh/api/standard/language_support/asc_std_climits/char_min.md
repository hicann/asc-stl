# CHAR_MIN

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

`CHAR_MIN` 给出目标平台 `char` 可表示的最小整数值。普通 char 的范围由目标所选的符号性决定。

## 声明

直接使用 `CHAR_MIN`，不带括号。在 950PR 上，表达式的类型为 `int`。

## 约束说明

普通 `char` 的范围取决于编译选项。需要固定符号性时，可显式使用 `signed char` 或 `unsigned char`。

## 调用示例

### SIMT 编程：压缩邻域偏移

使用覆盖全部 `count` 个输出的一维网格，每个有效线程写一个结果。把有符号邻域偏移压缩到普通 `char` 的取值范围。先按本次编译的 `CHAR_MIN` 和 `CHAR_MAX` 截断，再缩窄转换。输入和输出各有 `count` 个元素。对 `[-300,-1,0,300]`，有符号 8 位 `char` 得到 `[-128,-1,0,127]`，无符号 8 位 `char` 得到 `[0,0,0,255]`。

```cpp
#include <asc/std/climits>
#include <asc/std/cstdint>
#include <asc/std/algorithm>

__global__ void clip_char_offsets(const int* offsets, char* compact, unsigned count)
{
    const auto i = static_cast<asc::std::uintmax_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int bounded = asc::std::clamp(offsets[i], int(CHAR_MIN), int(CHAR_MAX));
    compact[i] = static_cast<char>(bounded);
}
```

## 关联API

- [本头文件的接口列表](asc_std_climits.md)
