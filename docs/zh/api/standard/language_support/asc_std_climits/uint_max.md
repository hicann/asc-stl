# UINT_MAX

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

`UINT_MAX` 给出 `unsigned int` 可表示的最大整数值。

标准语义参考：[cppreference `climits`](https://en.cppreference.com/w/cpp/header/climits)。

## 声明

直接使用 `UINT_MAX`，不带括号。在 950PR 上，表达式的类型为 `unsigned int`。

## 约束说明

转换到无符号类型时，结果按该类型的取值个数取模。把最大值加一再转回该类型会得到零。

## 调用示例

### SIMT 编程：查找组内首个有效位置

使用覆盖全部 `count` 个输出的一维网格，每个有效线程写一个结果。每个线程在 4 个标志中查找第一项非零值，写入局部下标 0～3，全部为零时写 `UINT_MAX`。输入有 `4 × count` 项，输出有 `count` 项。三组标志 `[0,0,0,0]`、`[0,2,0,1]`、`[1,0,0,0]` 得到 `[UINT_MAX,1,0]`。

```cpp
#include <asc/std/climits>
#include <asc/std/cstdint>
#include <asc/std/algorithm>

__global__ void first_active_lane(const unsigned* flags, unsigned* lanes, unsigned count)
{
    const auto i = static_cast<asc::std::uintmax_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const auto group = flags + 4 * i;
    const auto end = group + 4;
    const auto first = asc::std::find_if(group, end, [](unsigned flag) { return flag != 0; });
    lanes[i] = first == end ? UINT_MAX : static_cast<unsigned>(first - group);
}
```

## 关联API

- [本头文件的接口列表](asc_std_climits.md)
