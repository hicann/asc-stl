# 最小宽度整数范围宏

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

头文件为 `<asc/std/cstdint>`。

这些宏给出最小宽度整数别名的实际范围。N 是要求的最低位宽，具体上、下界取决于目标选择的类型。

## 声明

以下均为整型常量宏，不接收参数。宏名在预处理阶段直接使用；对应整数类型在 asc::std 命名空间中。

`INT_LEAST8_MIN`, `INT_LEAST8_MAX`, `UINT_LEAST8_MAX`, `INT_LEAST16_MIN`, `INT_LEAST16_MAX`, `UINT_LEAST16_MAX`, `INT_LEAST32_MIN`, `INT_LEAST32_MAX`, `UINT_LEAST32_MAX`, `INT_LEAST64_MIN`, `INT_LEAST64_MAX`, `UINT_LEAST64_MAX`

## 约束说明

每组含有符号最小值、有符号最大值和无符号最大值。无符号类型的最小值为 0，无单独的 UINT…_MIN 宏。

## 调用示例

### SIMT 编程：合并紧凑计数

使用一维网格覆盖 `count` 个任务，每个有效线程负责一项。合并两个分片的非零计数，结果存回 `uint_least16_t`。用该别名自身的宏 `UINT_LEAST16_MAX` 检查上界，饱和计数不依赖这个类型恰好为 16 位。每对输入产生一个输出。令 `M = UINT_LEAST16_MAX`，`[(1,2),(M,0),(M−1,2)]` 得到 `[3,M,M]`。

```cpp
#include <asc/std/cstdint>

__global__ void merge_sparse_counts(const asc::std::uint_least16_t* count_pairs, asc::std::uint_least16_t* totals, unsigned count)
{
    const auto i = static_cast<asc::std::uint64_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const auto pair = count_pairs + 2 * i;
    const auto limit = UINT_LEAST16_MAX;
    totals[i] = pair[1] > limit - pair[0] ? limit : pair[0] + pair[1];
}
```

## 关联API

- [本头文件的接口列表](asc_std_cstdint.md)
