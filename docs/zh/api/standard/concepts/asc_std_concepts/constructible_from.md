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

### SIMT 编程：构造采样索引

一维网格逐项处理两组整数数据。泛型处理函数在编译期检查其操作对该实例类型成立，内核写回每项计算结果。 示例中所有窄格式值均位于 short 的表示范围内。

```cpp
#include <asc/std/concepts>

namespace concept_constructible_from {
template<class T>
CANN_ASC_STL_API T select(T x, T y)
{
    static_assert(asc::std::constructible_from<T, short>);
    return T(static_cast<short>(x));
}
}

__global__ void apply_constructible_from(const int* left, const int* right,
                          int* result, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i < count) {
        result[i] = concept_constructible_from::select(left[i], right[i]);
    }
}
```

## 关联API

- [本头文件的接口列表](asc_std_concepts.md)
