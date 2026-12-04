# asc::std::ratio::num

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

`asc::std::ratio::num`给出约分后的带符号分子。

标准语义参考：[cppreference `ratio`](https://en.cppreference.com/w/cpp/header/ratio)。

## 声明

`asc::std::ratio<Numerator, Denominator>::num`是类型为`const intmax_t`的静态`constexpr`成员。其值为分子除以最大公约数，并把分母的符号并入分子。

```cpp
using R = asc::std::ratio<6, -8>;
static_assert(R::num == -3);
static_assert(R::den == 4);
```

## 约束说明

分母必须非零。此实现先取分子和分母的绝对值，再约分，因此两项模板实参都不能是 `INTMAX_MIN`。结果的分母总是正数。

## 调用示例

单核调用时，`out` 至少容纳 4 个 `int`。num 保存约分后的带符号分子，类型是 intmax_t。分母为负时符号移到分子；分子与分母都为负则得到正分子。大分子除以公因数 2，并把分母的负号移至分子。直接比较 intmax_t 值，避免写入 int 时截断。预期写入 `[-3, 3, 0, 1]`。

```cpp
#include <asc/std/ratio>
#include <asc/std/type_traits>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_ratio_ratio_num(__gm__ int* out)
{
    out[0] = s::ratio<6, -8>::num;
    out[1] = s::ratio<-6, -8>::num;
    out[2] = s::ratio<0, -8>::num;
    using big = s::ratio<9223372036854775806LL, -2>;
    static_assert(s::is_same_v<decltype(big::num), const s::intmax_t>);
    out[3] = big::num == -4611686018427387903LL;
}
```

## 关联API

- [本头文件的接口列表](asc_std_ratio.md)
