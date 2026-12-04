# asc::std::regular_invocable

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

判断给定实参类型能否调用该对象。使用者还须保证等价输入产生等价结果，且调用不会修改函数对象或实参。

标准语义参考：[cppreference `concepts`](https://en.cppreference.com/w/cpp/header/concepts)。

## 声明

C++17 中的变量模板

```cpp
namespace asc::std {
template <class Fn, class... Args>
inline constexpr bool regular_invocable = invocable<Fn, Args...>;
}
```

C++20 中的概念

```cpp
namespace asc::std {
template <class Fn, class... Args>
concept regular_invocable = invocable<Fn, Args...>;
}
```

Fn 是可调用对象的类型。Args... 按调用顺序给出参数类型；调用还须对相同输入给出相等结果并保持对象和参数的值。

## 约束说明

- 语法判定与invocable相同；另外要求调用保持相等性，且不修改函数对象或实参。这些语义要求不会仅靠概念值自动验证。

## 调用示例

单核调用时，`out` 至少容纳 5 个 `int`。IsPositive 只读取参数，同一输入总产生同一结果。int 和可转为 int 的 short 可调用，int* 不可调用。编译器检查调用表达式；保持输入和函数对象不变由实现者保证。 Advance 的调用表达式有效，编译时检查为真。它把同一实参从 1 改为 2，因此不满足该概念的运行时要求。预期写入 `[1, 0, 1, 1, 2]`。

```cpp
#include <asc/std/concepts>

namespace s = asc::std;

struct IsPositive {
    CANN_ASC_STL_API bool operator()(int v) const { return v > 0; }
};

struct Advance { CANN_ASC_STL_API int operator()(int& v) const { return ++v; } };

extern "C" __global__ __vector__ void example_concepts_regular_invocable(__gm__ int* out)
{
    out[0] = s::regular_invocable<IsPositive, int>;
    out[1] = s::regular_invocable<IsPositive, int*>;
    out[2] = s::regular_invocable<IsPositive, short>;
    int value = 1;
    out[3] = s::regular_invocable<Advance, int&>;
    Advance{}(value);
    out[4] = value;
}
```

## 关联API

- [本头文件的接口列表](asc_std_concepts.md)
