# 快速整数范围宏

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

这些宏给出快速整数别名的实际范围。若实现选择比 N 更宽的类型，最大值也能大于精确 N 位整数的最大值。

## 声明

以下均为整型常量宏，不接收参数。宏名在预处理阶段直接使用；对应整数类型在 asc::std 命名空间中。

`INT_FAST8_MIN`, `INT_FAST8_MAX`, `UINT_FAST8_MAX`, `INT_FAST16_MIN`, `INT_FAST16_MAX`, `UINT_FAST16_MAX`, `INT_FAST32_MIN`, `INT_FAST32_MAX`, `UINT_FAST32_MAX`, `INT_FAST64_MIN`, `INT_FAST64_MAX`, `UINT_FAST64_MAX`

## 约束说明

每组含有符号最小值、有符号最大值和无符号最大值。无符号类型的最小值为 0，无单独的 UINT…_MIN 宏。

## 调用示例

### SIMT 编程：标记可倍增的得分

使用一维网格覆盖 `count` 个任务，每个有效线程负责一项。标记 `int_fast16_t` 得分能否安全乘 2，供后续增益算子选择普通或饱和路径。直接检查目标别名的实际边界，无需先乘。令 `L = INT_FAST16_MIN`、`H = INT_FAST16_MAX`，输入 `[L,L+1,0,H/2,H/2+1]` 得到 `[0,0,1,1,0]`。950PR 实测工具链中该 fast 类型为 64 位，而 `int_least16_t` 为 16 位。

```cpp
#include <asc/std/cstdint>

__global__ void can_shift_scores(const asc::std::int_fast16_t* scores, asc::std::uint8_t* safe, unsigned count)
{
    const auto i = static_cast<asc::std::uint64_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const auto score = scores[i];
    safe[i] = score >= INT_FAST16_MIN / 2 && score <= INT_FAST16_MAX / 2;
}
```

## 关联API

- [本头文件的接口列表](asc_std_cstdint.md)
