# asc::std::strict_weak_order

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

判断二元条件可否用于给定的两种类型。用它表示严格弱序还需满足排序规则，例如任意值都不能排在自身之前。

标准语义参考：[cppreference `concepts`](https://en.cppreference.com/w/cpp/header/concepts)。

## 声明

C++17 中的变量模板

```cpp
namespace asc::std {
template <class R, class T, class U>
inline constexpr bool strict_weak_order = relation<R, T, U>;
}
```

C++20 中的概念

```cpp
namespace asc::std {
template <class R, class T, class U>
concept strict_weak_order = relation<R, T, U>;
}
```

R 是二元判定函数的类型，T、U 是元素类型。检查使用 (T,T)、(U,U)、(T,U)、(U,T) 作为实参时能否得到可用的布尔结果。

## 约束说明

- 语法条件为relation<R,T,U>；还要求严格关系非自反、传递，且由互不小于定义的等价关系满足传递性。编译器不自动证明这些数学性质。

## 调用示例

单核调用时，`out` 至少容纳 5 个 `int`。Less 使用两个 int 参数，short 也可参与。int* 不能转为 int，所以混合指针的调用失败。整数小于关系不会把任何数排在自身之前，同序比较具有传递性。编译器能检查调用形式，排序规则的这些性质还需由实现者保证。 LessEqual 在类型上通过检查，实际将 2 排在自身之前，违反严格弱序的反自反要求。预期写入 `[1, 0, 1, 1, 1]`。

```cpp
#include <asc/std/concepts>

namespace s = asc::std;

struct Less {
    CANN_ASC_STL_API bool operator()(int a, int b) const { return a < b; }
};

struct LessEqual { CANN_ASC_STL_API bool operator()(int a, int b) const { return a <= b; } };

extern "C" __global__ __vector__ void example_concepts_strict_weak_order(__gm__ int* out)
{
    out[0] = s::strict_weak_order<Less, int, short>;
    out[1] = s::strict_weak_order<Less, int, int*>;
    out[2] = s::strict_weak_order<Less, int, int>;
    out[3] = s::strict_weak_order<LessEqual, int, int>;
    out[4] = LessEqual{}(2, 2);
}
```

## 关联API

- [本头文件的接口列表](asc_std_concepts.md)
