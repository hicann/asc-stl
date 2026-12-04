# asc::std::partial_ordering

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

头文件路径为：`<asc/std/compare>`。

`asc::std::partial_ordering`表示可包含无序状态的部分排序结果。

标准语义参考：[cppreference `compare`](https://en.cppreference.com/w/cpp/header/compare)。

## 声明

```cpp
namespace asc::std {
class partial_ordering {
public:
    static const partial_ordering less, equivalent, greater, unordered;
    constexpr explicit partial_ordering(signed char value) noexcept;
    constexpr signed char value() const noexcept;
};

constexpr bool operator==(partial_ordering left, partial_ordering right) noexcept;
constexpr bool operator==(partial_ordering result, void*) noexcept;
constexpr bool operator==(void*, partial_ordering result) noexcept;
constexpr bool operator!=(partial_ordering left, partial_ordering right) noexcept;
constexpr bool operator!=(partial_ordering result, void*) noexcept;
constexpr bool operator!=(void*, partial_ordering result) noexcept;
constexpr bool operator<(partial_ordering result, void*) noexcept;
constexpr bool operator<(void*, partial_ordering result) noexcept;
constexpr bool operator<=(partial_ordering result, void*) noexcept;
constexpr bool operator<=(void*, partial_ordering result) noexcept;
constexpr bool operator>(partial_ordering result, void*) noexcept;
constexpr bool operator>(void*, partial_ordering result) noexcept;
constexpr bool operator>=(partial_ordering result, void*) noexcept;
constexpr bool operator>=(void*, partial_ordering result) noexcept;
} // namespace asc::std
```

## 约束说明

unordered 表示两个输入之间无法确定方向或等价关系，例如 NaN 和一个有限浮点数。命名对象的编码分别是 less 为 −1、equivalent 为 0、greater 为 1。unordered 的编码为 2。显式构造函数接受 signed char，value() 原样返回这个字节。表示比较结果时可直接使用上述命名常量。

两个同类别结果之间的相等比较检查存储的编码是否相同。与零比较时使用整数字面量 0 或 nullptr，声明中零一侧的形参类型为 void*。例如，结果小于零表示原比较中左侧输入排在右侧输入之前。

## 调用示例

末项用 signed char 的 0 构造等价结果并读回其值。单核调用时，`out` 至少容纳 12 个 `int`。与字面量 0 比较表示检查比较结果的方向；左右交换后，相应地反转关系符。示例还调用本实现公开的 signed char 构造函数与 value()，以 −1 表示 less。unordered 和自身是同一种比较结果。它和 0 不相等，也没有方向。预期写入 `[1, 1, 1, 1, 1, 1, 1, 0, -1, 1, 1, 0, 1]`。

```cpp
#include <asc/std/compare>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_compare_partial_ordering(__gm__ int* out)
{
    using O = s::partial_ordering;
    const O less = O::less, middle = O::equivalent, greater = O::greater;
    out[0] = less < 0 && 0 > less;
    out[1] = less <= 0 && 0 >= less;
    out[2] = greater > 0 && 0 < greater;
    out[3] = greater >= 0 && 0 <= greater;
    out[4] = middle == 0 && 0 == middle;
    out[5] = less != 0 && 0 != greater;
    out[6] = O::equivalent == middle && less != greater;
    out[7] = greater < 0;
    const O explicit_less{static_cast<signed char>(-1)};
    out[8] = explicit_less.value();
    const O u = O::unordered;
    out[9] = u == u;
    out[10] = u != 0;
    out[11] = u < 0 || u <= 0 || u > 0 || u >= 0 ||
              0 < u || 0 <= u || 0 > u || 0 >= u;
    out[12] = O{static_cast<signed char>(0)}.value() == 0;
}
```

## 关联API

- [本头文件的接口列表](asc_std_compare.md)
