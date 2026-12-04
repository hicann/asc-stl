# asc::std::totally_ordered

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

判断同类型的两个值能否用相等、不等及大小比较运算符比较，且这些比较应给出一致的全序。

标准语义参考：[cppreference `concepts`](https://en.cppreference.com/w/cpp/header/concepts)。

## 声明

C++17 中的变量模板

```cpp
namespace asc::std {
template <class T>
inline constexpr bool totally_ordered = __weakly_equality_comparable_with<T, T> && __partially_ordered_with<T, T>;
}
```

C++20 中的概念

```cpp
namespace asc::std {
template <class T>
concept totally_ordered = equality_comparable<T> && __partially_ordered_with<T, T>;
}
```

T 是待检查的类型。可以传入对象类型、引用类型或带 const、volatile 限定的类型。

## 约束说明

- T须可相等比较，并对const左值支持<、>、<=和>=的布尔测试；关系须满足全序语义。

## 调用示例

单核调用时，`out` 至少容纳 3 个 `int`。有符号和无符号整数均有相等及大小比较运算。Record 没有这些运算。示例所用整数类型的比较也符合全序规则。预期写入 `[1, 0, 1]`。

```cpp
#include <asc/std/concepts>

namespace s = asc::std;

struct Record { int id; };

extern "C" __global__ __vector__ void example_concepts_totally_ordered(__gm__ int* out)
{
    out[0] = s::totally_ordered<int>;
    out[1] = s::totally_ordered<Record>;
    out[2] = s::totally_ordered<unsigned int>;
}
```

## 关联API

- [本头文件的接口列表](asc_std_concepts.md)
