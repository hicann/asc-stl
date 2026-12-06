# asc::std::unsigned_integral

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

判断一个类型是否为不带符号的整数类型。这个条件也包含 bool。

标准语义参考：[cppreference `concepts`](https://en.cppreference.com/w/cpp/header/concepts)。

## 声明

C++17 中的变量模板

```cpp
namespace asc::std {
template <class T>
inline constexpr bool unsigned_integral = integral<T> && !signed_integral<T>;
}
```

C++20 中的概念

```cpp
namespace asc::std {
template <class T>
concept unsigned_integral = integral<T> && !signed_integral<T>;
}
```

T 是待检查的类型。可以传入对象类型、引用类型或带 const、volatile 限定的类型。

## 约束说明

- T满足`integral<T>`且不满足`signed_integral<T>`；与标准定义一致，bool也满足此条件。

## 调用示例

单核调用时，`out` 至少容纳 3 个 `int`。unsigned int 通过，int 不通过。这里按“整数且非有符号”判断，因此 bool 也通过。预期写入 `[1, 0, 1]`。

```cpp
#include <asc/std/concepts>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_concepts_unsigned_integral(__gm__ int* out)
{
    out[0] = s::unsigned_integral<unsigned int>;
    out[1] = s::unsigned_integral<int>;
    out[2] = s::unsigned_integral<bool>;
}
```

## 关联API

- [本头文件的接口列表](asc_std_concepts.md)
