# asc::std::constructible_from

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

判断能否用给定类型的参数构造对象，并保证对象销毁时不抛出异常。

标准语义参考：[cppreference `concepts`](https://en.cppreference.com/w/cpp/header/concepts)。

## 声明

C++17 中的变量模板

```cpp
namespace asc::std {
template <class T, class... Args>
inline constexpr bool constructible_from = destructible<T> && is_constructible_v<T, Args...>;
}
```

C++20 中的概念

```cpp
namespace asc::std {
template <class T, class... Args>
concept constructible_from = destructible<T> && is_constructible_v<T, Args...>;
}
```

T 是要构造的类型，Args... 是按构造顺序列出的零个或多个参数类型。

## 约束说明

- T满足destructible，且is_constructible_v<T,Args...>为true。

## 调用示例

单核调用时，`out` 至少容纳 5 个 `int`。Count 能用 int 直接构造，即使构造函数标为 explicit。省略该实参时没有默认构造函数。引用也可由可绑定的左值初始化。 Pair 有两个参数，顺序是 int、const int*。按原顺序查询成功，交换顺序失败。预期写入 `[1, 0, 1, 1, 0]`。

```cpp
#include <asc/std/concepts>

namespace s = asc::std;

struct Count { CANN_ASC_STL_API explicit Count(int); };

struct Pair { CANN_ASC_STL_API Pair(int, const int*); };

extern "C" __global__ __vector__ void example_concepts_constructible_from(__gm__ int* out)
{
    out[0] = s::constructible_from<Count, int>;
    out[1] = s::constructible_from<Count>;
    out[2] = s::constructible_from<int&, int&>;
    out[3] = s::constructible_from<Pair, int, const int*>;
    out[4] = s::constructible_from<Pair, const int*, int>;
}
```

## 关联API

- [本头文件的接口列表](asc_std_concepts.md)
