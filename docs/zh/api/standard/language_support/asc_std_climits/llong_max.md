# LLONG_MAX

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

`LLONG_MAX` 给出目标平台 `long long` 可表示的最大整数值。

## 声明

直接使用 `LLONG_MAX`，不带括号。在 950PR 上，表达式的类型为 `long long`。

## 约束说明

检测范围时可直接与 `LLONG_MAX` 比较。有符号整数的运算结果必须在运算类型的范围内。

## 调用示例

### SIMT 编程：更新饱和计数器

使用覆盖全部 `count` 个输出的一维网格，每个有效线程写一个结果。给每个事件计数器增加 3，超过有符号 64 位上限时保留最大值。加之前和 `LLONG_MAX - 3` 比较，输入 `[0,LLONG_MAX-3,LLONG_MAX-2,LLONG_MAX]` 得到 `[3,LLONG_MAX,LLONG_MAX,LLONG_MAX]`。

```cpp
#include <asc/std/climits>
#include <asc/std/cstdint>

__global__ void saturate_counter_updates(const long long* counts, long long* updated, unsigned count)
{
    const auto i = static_cast<asc::std::uintmax_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    constexpr long long increment = 3;
    const auto value = counts[i];
    updated[i] = value > LLONG_MAX - increment ? LLONG_MAX : value + increment;
}
```

## 关联API

- [本头文件的接口列表](asc_std_climits.md)
