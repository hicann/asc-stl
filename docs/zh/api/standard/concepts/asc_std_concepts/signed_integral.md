# asc::std::signed_integral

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

判断类型是否为可以表示负数的整数类型。

标准语义参考：[cppreference `concepts`](https://en.cppreference.com/w/cpp/header/concepts)。

## 声明

C++17 中的变量模板

```cpp
namespace asc::std {
template <class T>
inline constexpr bool signed_integral = integral<T> && is_signed_v<T>;
}
```

C++20 中的概念

```cpp
namespace asc::std {
template <class T>
concept signed_integral = integral<T> && is_signed_v<T>;
}
```

T 是待检查的类型。可以传入对象类型、引用类型或带 const、volatile 限定的类型。

## 约束说明

- T同时满足`integral<T>`与`is_signed_v<T>`。

## 调用示例

单核调用时，`out` 至少容纳 3 个 `int`。signed char 是有符号整数。unsigned int 不带符号，float 虽可表示负数但不是整数。预期写入 `[1, 0, 0]`。

```cpp
#include <asc/std/concepts>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_concepts_signed_integral(__gm__ int* out)
{
    out[0] = s::signed_integral<signed char>;
    out[1] = s::signed_integral<unsigned int>;
    out[2] = s::signed_integral<float>;
}
```

## 关联API

- [本头文件的接口列表](asc_std_concepts.md)
