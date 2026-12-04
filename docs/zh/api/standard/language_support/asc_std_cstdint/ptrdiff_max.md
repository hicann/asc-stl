# PTRDIFF_MAX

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

头文件路径为：`<asc/std/cstdint>`。

`PTRDIFF_MAX`给出 `ptrdiff_t` 的可表示上限，以整数常量表达式提供。

标准语义参考：[cppreference `cstdint`](https://en.cppreference.com/w/cpp/header/cstdint)。

## 声明

`<asc/std/cstdint>` 通过系统头 `<stdint.h>` 提供 `PTRDIFF_MAX`。

## 约束说明

指针差以数组元素为单位。即使两个指针属于同一数组，差值也必须在 `PTRDIFF_MIN` 到 `PTRDIFF_MAX` 之间。

## 调用示例

`out` 指向能容纳 2 个 `int` 的全局内存。宏 PTRDIFF_MAX 给出 ptrdiff_t 的上限。最大值为正数。它与最小值相加等于 −1，该运算在可表示范围内。预期写入 `[1, 1]`。

```cpp
#include <asc/std/cstdint>
#include <asc/std/cstddef>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_cstdint_ptrdiff_max(__gm__ int* out)
{
    constexpr s::ptrdiff_t high = PTRDIFF_MAX;
    out[0] = high > 0;
    out[1] = high + PTRDIFF_MIN == -1;
}
```

## 关联API

- [本头文件的接口列表](asc_std_cstdint.md)
