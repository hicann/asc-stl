# asc::std::convertible_to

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

判断源类型能否隐式转换为目标类型，同时允许显式转换。两种转换应得到相同的值。

标准语义参考：[cppreference `concepts`](https://en.cppreference.com/w/cpp/header/concepts)。

## 声明

C++17 中的变量模板

```cpp
namespace asc::std {
template <class From, class To>
inline constexpr bool convertible_to = __convertible_to_impl<From, To>;
}
```

C++20 中的概念

```cpp
namespace asc::std {
template <class From, class To>
concept convertible_to = is_convertible_v<From, To> && requires { static_cast<To>(::asc::std::declval<From>()); };
}
```

From 是源表达式的类型，To 是目标类型。模板参数顺序决定转换方向。

## 约束说明

- From可隐式转换为To，并且`static_cast<To>`(`declval<From>`())有效；相应显式和隐式转换还须满足一致的值语义。

## 调用示例

单核调用时，`out` 至少容纳 3 个 `int`。short 可以隐式转换成 int。Count 的构造函数仅允许显式构造，因此第二项为假。给指针所指对象增加 const 限定是合法转换。预期写入 `[1, 0, 1]`。

```cpp
#include <asc/std/concepts>

namespace s = asc::std;

struct Count { CANN_ASC_STL_API explicit Count(int); };

extern "C" __global__ __vector__ void example_concepts_convertible_to(__gm__ int* out)
{
    out[0] = s::convertible_to<short, int>;
    out[1] = s::convertible_to<int, Count>;
    out[2] = s::convertible_to<int*, const int*>;
}
```

## 关联API

- [本头文件的接口列表](asc_std_concepts.md)
