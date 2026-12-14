# LONG_MIN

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

`LONG_MIN` 给出目标平台 `long` 可表示的最小整数值。

## 声明

直接使用 `LONG_MIN`，不带括号。在 950PR 上，表达式的类型为 `long`。

## 约束说明

检测范围时可直接与 `LONG_MIN` 比较。有符号整数的运算结果必须在运算类型的范围内。

## 调用示例

### SIMT 编程：获取前一时间刻度

使用覆盖全部 `count` 个输出的一维网格，每个有效线程写一个结果。从每个时间戳取前一个时间刻度，最小可表示时间饱和到 `LONG_MIN`，避免在该值上执行减 1。输入 `[LONG_MIN,-1,0,1]` 得到 `[LONG_MIN,-2,-1,0]`。

```cpp
#include <asc/std/climits>
#include <asc/std/cstdint>

__global__ void saturate_previous_tick(const long* ticks, long* previous, unsigned count)
{
    const auto i = static_cast<asc::std::uintmax_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const long tick = ticks[i];
    previous[i] = (tick == LONG_MIN) ? LONG_MIN : tick - 1;
}
```

## 关联API

- [本头文件的接口列表](asc_std_climits.md)
