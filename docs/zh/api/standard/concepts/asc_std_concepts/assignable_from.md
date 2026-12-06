# asc::std::assignable_from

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

能否把右侧的值赋给左侧对象。左侧类型必须是左值引用，赋值后得到的仍是这个对象的引用。

标准语义参考：[cppreference `concepts`](https://en.cppreference.com/w/cpp/header/concepts)。

## 声明

C++17 中的变量模板

```cpp
namespace asc::std {
template <class Lhs, class Rhs>
inline constexpr bool assignable_from = __assignable_from_impl<Lhs, Rhs>;
}
```

C++20 中的概念

```cpp
namespace asc::std {
template <class Lhs, class Rhs>
concept assignable_from = is_lvalue_reference_v<Lhs> &&
    common_reference_with<__make_const_lvalue_ref<Lhs>, __make_const_lvalue_ref<Rhs>> && requires(Lhs lhs, Rhs&& rhs) {
        { lhs = ::asc::std::forward<Rhs>(rhs) } -> same_as<Lhs>;
    };
}
```

Lhs 给出赋值目标的引用类型，Rhs 是右侧表达式的类型。

## 约束说明

- Lhs须为左值引用；两侧底层对象的const左值引用须有兼容公共引用，并且lhs=`forward<Rhs>(rhs)`有效且结果类型恰为Lhs。

## 调用示例

单核调用时，`out` 至少容纳 3 个 `int`。short 可赋给 int 左值，赋值表达式返回 int&。const int& 不能接收新值，普通 int 类型也不满足左值引用要求。预期写入 `[1, 0, 0]`。

```cpp
#include <asc/std/concepts>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_concepts_assignable_from(__gm__ int* out)
{
    out[0] = s::assignable_from<int&, short>;
    out[1] = s::assignable_from<const int&, int>;
    out[2] = s::assignable_from<int, int>;
}
```

## 关联API

- [本头文件的接口列表](asc_std_concepts.md)
