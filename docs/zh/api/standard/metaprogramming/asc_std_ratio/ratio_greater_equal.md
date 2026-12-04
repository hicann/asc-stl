# asc::std::ratio_greater_equal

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

`asc::std::ratio_greater_equal`比较比例类型 `R1` 和 `R2` 的数值。满足 `R1 >= R2` 时为真。布尔结果保存在 `value` 成员中。

标准语义参考：[cppreference `ratio`](https://en.cppreference.com/w/cpp/header/ratio)。

## 声明

```cpp
namespace asc::std {
template<class R1, class R2> struct ratio_greater_equal;
} // namespace asc::std
```

## 约束说明

传入两个 `ratio` 类型。比较使用约分后的分子和分母，因此 `ratio<2, 4>` 和 `ratio<1, 2>` 表示同一个数。

## 调用示例

单核调用时，`out` 至少容纳 5 个 `int`。传入两个比例类型，用类模板的 value 成员判断左侧数值 >= 右侧数值。先比较两个相等的表示 1/2 与 −2/−4，再依次比较 −1/2 与 1/2、1/2 与 −1/2。最后通过类对象的 operator() 和 bool 转换比较两个接近 1 的大分数：L=1−1/M 比 R=1−1/(M−1) 更大，直接相乘求交叉积会超出 64 位。预期写入 `[1, 0, 1, 1, 1]`。

```cpp
#include <asc/std/ratio>
#include <asc/std/type_traits>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_ratio_ratio_greater_equal(__gm__ int* out)
{
    using half = s::ratio<1, 2>;
    using same = s::ratio<-2, -4>;
    using negative = s::ratio<1, -2>;
    out[0] = s::ratio_greater_equal<half, same>::value;
    out[1] = s::ratio_greater_equal<negative, half>::value;
    out[2] = s::ratio_greater_equal<half, negative>::value;
    constexpr s::intmax_t M = 9223372036854775807LL;
    using L = s::ratio<M - 1, M>;
    using R = s::ratio<M - 2, M - 1>;
    using relation = s::ratio_greater_equal<L, R>;
    static_assert(s::is_same_v<typename relation::value_type, bool>);
    out[3] = relation{}();
    out[4] = static_cast<bool>(relation{});
}
```

## 关联API

- [本头文件的接口列表](asc_std_ratio.md)
