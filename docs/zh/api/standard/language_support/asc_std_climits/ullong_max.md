# ULLONG_MAX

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

`ULLONG_MAX` 给出 `unsigned long long` 可表示的最大整数值。

标准语义参考：[cppreference `climits`](https://en.cppreference.com/w/cpp/header/climits)。

## 声明

直接使用 `ULLONG_MAX`，不带括号。在 950PR 上，表达式的类型为 `unsigned long long`。

## 约束说明

转换到无符号类型时，结果按该类型的取值个数取模。把最大值加一再转回该类型会得到零。

## 调用示例

### SIMT 编程：计算剩余序列号数量

使用覆盖全部 `count` 个输出的一维网格，每个有效线程写一个结果。计算每条流在 64 位序列号耗尽前可再分配的编号数。输入是已分配的最后一个编号；从 `ULLONG_MAX` 中减去该编号，无需进行可能回绕的 “最后一个编号 + 1”。输入 `[0,ULLONG_MAX-2,ULLONG_MAX]` 得到 `[ULLONG_MAX,2,0]`。

```cpp
#include <asc/std/climits>
#include <asc/std/cstdint>

__global__ void remaining_sequence_ids(const unsigned long long* last_ids, unsigned long long* remaining, unsigned count)
{
    const auto i = static_cast<asc::std::uintmax_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    remaining[i] = ULLONG_MAX - last_ids[i];
}
```

## 关联API

- [本头文件的接口列表](asc_std_climits.md)
