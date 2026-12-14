# CHAR_MAX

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

`CHAR_MAX` 给出目标平台 `char` 可表示的最大整数值。普通 char 的范围由目标所选的符号性决定。

## 声明

直接使用 `CHAR_MAX`，不带括号。在 950PR 上，表达式的类型为 `int`。

## 约束说明

普通 `char` 的范围取决于编译选项。需要固定符号性时，可显式使用 `signed char` 或 `unsigned char`。

## 调用示例

### SIMT 编程：检查紧凑类别编号

使用覆盖全部 `count` 个输出的一维网格，每个有效线程写一个结果。将非负类别编号装入普通 `char` 字段前，用 `CHAR_MAX` 筛出能表示的编号。`ids` 与 `fits` 各有 `count` 项。输入 `[0,127,128,255,256]` 时，若普通 `char` 为有符号 8 位，输出 `[1,1,0,0,0]`；若为无符号 8 位，输出 `[1,1,1,1,0]`。

```cpp
#include <asc/std/climits>
#include <asc/std/cstdint>

__global__ void mark_compact_ids(const unsigned* ids, unsigned* fits, unsigned count)
{
    const auto i = static_cast<asc::std::uintmax_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    fits[i] = ids[i] <= static_cast<unsigned>(CHAR_MAX);
}
```

## 关联API

- [本头文件的接口列表](asc_std_climits.md)
