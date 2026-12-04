# asc::std::float_round_style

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

头文件路径为：`<asc/std/limits>`。

`asc::std::float_round_style`列出浮点运算采用的舍入类别。

标准语义参考：[cppreference `limits`](https://en.cppreference.com/w/cpp/header/limits)。

## 声明

```cpp
namespace asc::std {
enum float_round_style {
    round_indeterminate = -1, round_toward_zero = 0, round_to_nearest = 1,
    round_toward_infinity = 2, round_toward_neg_infinity = 3
};
}
```

## 约束说明

- 这是含完整枚举值定义的非作用域枚举，枚举常量位于asc::std命名空间中。
- numeric_limits报告所查询类型的表示或舍入特征；枚举值本身不会改变硬件浮点状态。

## 调用示例

单核调用时，`out` 至少容纳 7 个 `int`。读取类型报告的舍入方式。float 报告取最近可表示值，int 报告向零取整。随后输出五个枚举成员的整数编码，对应未知、向零、取最近值、向正无穷、向负无穷。预期写入 `[1, 1, -1, 0, 1, 2, 3]`。

```cpp
#include <asc/std/limits>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_limits_float_round_style(__gm__ int* out)
{
    const s::float_round_style mode = s::numeric_limits<float>::round_style;
    out[0] = mode == s::round_to_nearest;
    out[1] = s::numeric_limits<int>::round_style == s::round_toward_zero;
    out[2] = static_cast<int>(s::round_indeterminate);
    out[3] = static_cast<int>(s::round_toward_zero);
    out[4] = static_cast<int>(s::round_to_nearest);
    out[5] = static_cast<int>(s::round_toward_infinity);
    out[6] = static_cast<int>(s::round_toward_neg_infinity);
}
```

## 关联API

- [本头文件的接口列表](asc_std_limits.md)
