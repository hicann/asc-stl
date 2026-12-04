# asc::std::ratio_divide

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

`asc::std::ratio_divide`接收两个比例类型 `R1` 和 `R2`，返回表示 `R1 / R2` 的约分类型。可用其 `num`、`den` 读取结果。

标准语义参考：[cppreference `ratio`](https://en.cppreference.com/w/cpp/header/ratio)。

## 声明

```cpp
namespace asc::std {
template <class R1, class R2>
using ratio_divide = typename __ratio_divide<R1, R2>::type;
}
```

## 约束说明

模板参数 `R1` 和 `R2` 为比例类型。运算的中间整数及约分后的分子、分母须能用 `intmax_t` 表示。 除数 `R2` 的分子必须非零。

## 调用示例

单核调用时，`out` 至少容纳 6 个 `int`。两个实参都是比例类型。第一组计算 (−1/2) ÷ (1/3)，读取结果的分子和正分母，得到 -3/2。第二次用同一个非零比例相除，得到 1/1。除数的分子必须非零。再取 64 位 intmax_t 最大值 M。同一个非零大分数相除为 1，结果的分母归约为 1。预期写入 `[-3, 2, 1, 1, 1, 1]`。

```cpp
#include <asc/std/ratio>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_ratio_ratio_divide(__gm__ int* out)
{
    using left = s::ratio<1, -2>;
    using right = s::ratio<1, 3>;
    using result = s::ratio_divide<left, right>;
    using boundary = s::ratio_divide<left, left>;
    out[0] = result::num;
    out[1] = result::den;
    out[2] = boundary::num;
    out[3] = boundary::den;
    constexpr s::intmax_t M = 9223372036854775807LL;
    using wide = s::ratio_divide<s::ratio<M, 3>, s::ratio<M, 3>>;
    out[4] = wide::num;
    out[5] = wide::den;
}
```

## 关联API

- [本头文件的接口列表](asc_std_ratio.md)
