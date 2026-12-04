# asc::std::atto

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

头文件路径为：`<asc/std/ratio>`。

`asc::std::atto`是国际单位制前缀的比例类型，换算到基本单位时乘以 `10^-18`。

标准语义参考：[cppreference `ratio`](https://en.cppreference.com/w/cpp/header/ratio)。

## 声明

```cpp
namespace asc::std {
using atto = ratio<1LL, 1000000000000000000LL>;
} // namespace asc::std
```

## 约束说明

这是已经定义的类型别名，直接用作模板实参即可。读取 `num` 和 `den` 可分别得到该单位换算因子的分子和分母。

## 调用示例

单核调用时，`out` 至少容纳 5 个 `int`。atto 是一个比例类型，表示一个带此前缀的单位等于 基本单位的 1/1000000000000000000。分子和分母可直接按 intmax_t 比较，最后用 1 除以该比例，验证反向换算系数为 1000000000000000000/1。比较两个实际前缀：一个 femto 单位等于 1000 个 atto 单位；后两项写出该换算比例的分子、分母。预期写入 `[1, 1, 1, 1000, 1]`。

```cpp
#include <asc/std/ratio>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_ratio_atto(__gm__ int* out)
{
    using scale = s::atto;
    using reciprocal = s::ratio_divide<s::ratio<1>, scale>;
    out[0] = scale::num == 1LL;
    out[1] = scale::den == 1000000000000000000LL;
    out[2] = reciprocal::num == 1000000000000000000LL && reciprocal::den == 1LL;
    using between = s::ratio_divide<s::femto, s::atto>;
    out[3] = between::num;
    out[4] = between::den;
}
```

## 关联API

- [本头文件的接口列表](asc_std_ratio.md)
