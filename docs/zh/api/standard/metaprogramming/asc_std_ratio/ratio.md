# asc::std::ratio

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

`asc::std::ratio`的两个模板实参分别是分子、分母，类型均为 `intmax_t`。省略分母时取 1。`num`、`den` 给出约分结果，`type` 给出以约分结果为实参的比例类型。

标准语义参考：[cppreference `ratio`](https://en.cppreference.com/w/cpp/header/ratio)。

## 声明

```cpp
namespace asc::std {
template<intmax_t Numerator, intmax_t Denominator = 1> class ratio;
} // namespace asc::std
```

## 约束说明

分母必须非零。此实现先取分子和分母的绝对值，再约分，因此两项模板实参都不能是 `INTMAX_MIN`。结果的分母总是正数。

## 调用示例

单核调用时，`out` 至少容纳 8 个 `int`。模板参数是编译期整数。只传 5 时分母默认为 1。6/−8 约分为 −3/4，零分子总是约分为 0/1。分母必须非零。num 和 den 均为 const intmax_t。归约后的 type 是 ratio<-3,4>；参与模板实例化的原始 6、−8 保留在原类型中，所以两种原始类型可以不同。预期写入 `[5, 1, -3, 4, 0, 1, 1, 0]`。

```cpp
#include <asc/std/ratio>
#include <asc/std/type_traits>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_ratio_ratio(__gm__ int* out)
{
    using whole = s::ratio<5>;
    using fraction = s::ratio<6, -8>;
    using zero = s::ratio<0, -8>;
    out[0] = whole::num;
    out[1] = whole::den;
    out[2] = fraction::num;
    out[3] = fraction::den;
    out[4] = zero::num;
    out[5] = zero::den;
    using same_fraction = s::ratio<-3, 4>;
    static_assert(s::is_same_v<decltype(fraction::num), const s::intmax_t>);
    static_assert(s::is_same_v<decltype(fraction::den), const s::intmax_t>);
    out[6] = s::is_same_v<fraction::type, same_fraction>;
    out[7] = s::is_same_v<fraction, same_fraction>;
}
```

## 关联API

- [本头文件的接口列表](asc_std_ratio.md)
