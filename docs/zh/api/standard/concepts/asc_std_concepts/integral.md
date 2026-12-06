# asc::std::integral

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

判断类型是否为整数类型，字符类型和 bool 也在其中。

标准语义参考：[cppreference `concepts`](https://en.cppreference.com/w/cpp/header/concepts)。

## 声明

C++17 中的变量模板

```cpp
namespace asc::std {
template <class T>
inline constexpr bool integral = is_integral_v<T>;
}
```

C++20 中的概念

```cpp
namespace asc::std {
template <class T>
concept integral = is_integral_v<T>;
}
```

T 是待检查的类型。可以传入对象类型、引用类型或带 const、volatile 限定的类型。

## 约束说明

- `is_integral_v<T>`为true，包括bool及相应cv限定类型。

## 调用示例

单核调用时，`out` 至少容纳 4 个 `int`。const 不影响 int 的整数分类。float 属浮点类型；bool 只有两个值，但也属于整数类型。 示例还用同一条件声明辅助函数 twice。支持原生概念时写作受约束模板参数，C++17 使用 enable_if_t。传入 int 值 4，写回 8。预期写入 `[1, 0, 1, 8]`。

```cpp
#include <asc/std/concepts>

namespace s = asc::std;

#if defined(__cpp_concepts) && __cpp_concepts >= 201907L
template <s::integral T>
#else
template <class T, s::enable_if_t<s::integral<T>, int> = 0>
#endif
CANN_ASC_STL_API constexpr T twice(T value)
{
    return value + value;
}

extern "C" __global__ __vector__ void example_concepts_integral(__gm__ int* out)
{
    out[0] = s::integral<const int>;
    out[1] = s::integral<float>;
    out[2] = s::integral<bool>;
    out[3] = twice(4);
}
```

## 关联API

- [本头文件的接口列表](asc_std_concepts.md)
