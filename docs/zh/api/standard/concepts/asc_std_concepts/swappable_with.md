# asc::std::swappable_with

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

头文件路径为：`<asc/std/concepts>`。

判断两种类型是否可在两种参数顺序下互相交换，同时也能各自与同类型的值交换。

标准语义参考：[cppreference `concepts`](https://en.cppreference.com/w/cpp/header/concepts)。

## 声明

C++17 中的变量模板

```cpp
namespace asc::std {
template <class T, class U>
inline constexpr bool swappable_with = __swappable_with_impl<T, U>;
}
```

C++20 中的概念

```cpp
namespace asc::std {
template <class T, class U>
concept swappable_with = common_reference_with<T, U> && requires(T&& left, U&& right) {
    ::asc::std::ranges::__swap_cpo{}(::asc::std::forward<T>(left), ::asc::std::forward<T>(left));
    ::asc::std::ranges::__swap_cpo{}(::asc::std::forward<U>(right), ::asc::std::forward<U>(right));
    ::asc::std::ranges::__swap_cpo{}(::asc::std::forward<T>(left), ::asc::std::forward<U>(right));
    ::asc::std::ranges::__swap_cpo{}(
        ::asc::std::forward<U>(right), ::asc::std::forward<T>(left));
};
}
```

T 和 U 是要一起检查的两个类型，可分别带 const、volatile 或引用限定。

## 约束说明

- T与U有兼容公共引用，并且ranges::swap对T/T、U/U、T/U及U/T四种转发组合都可调用。

## 调用示例

单核调用时，`out` 至少容纳 3 个 `int`。一对 int 左值能互换。普通 int 实参类型在此检查中作为右值转发；临时值不能用作这一交换的目标。最后一组数组长度不同。预期写入 `[1, 0, 0]`。

```cpp
#include <asc/std/concepts>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_concepts_swappable_with(__gm__ int* out)
{
    out[0] = s::swappable_with<int&, int&>;
    out[1] = s::swappable_with<int, int>;
    out[2] = s::swappable_with<int(&)[2], int(&)[3]>;
}
```

## 关联API

- [本头文件的接口列表](asc_std_concepts.md)
