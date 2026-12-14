# asc::std::move_constructible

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

判断是否能从同类型右值直接或隐式构造对象。如果复制构造函数也接受该右值，这项检查同样可以成立。

标准语义参考：[cppreference `concepts`](https://en.cppreference.com/w/cpp/header/concepts)。

## 声明

C++17 中的变量模板

```cpp
namespace asc::std {
template <class T>
inline constexpr bool move_constructible = constructible_from<T, T> && convertible_to<T, T>;
}
```

C++20 中的概念

```cpp
namespace asc::std {
template <class T>
concept move_constructible = constructible_from<T, T> && convertible_to<T, T>;
}
```

T 是待检查的类型。可以传入对象类型、引用类型或带 const、volatile 限定的类型。

## 约束说明

- T同时满足constructible_from<T,T>与convertible_to<T,T>；初始化须符合移动构造的语义要求。

## 调用示例

### SIMT 编程：转移用于归约的候选值

一维网格逐项处理两组整数数据。泛型处理函数在编译期检查其操作对该实例类型成立，内核写回每项计算结果。

```cpp
#include <asc/std/concepts>

namespace concept_move_constructible {
template<class T>
CANN_ASC_STL_API T select(T x, T y)
{
    static_assert(asc::std::move_constructible<T>);
    T source(x);
    T candidate(static_cast<T&&>(source));
    return candidate < y ? y : candidate;
}
}

__global__ void apply_move_constructible(const int* left, const int* right,
                          int* result, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i < count) {
        result[i] = concept_move_constructible::select(left[i], right[i]);
    }
}
```

## 关联API

- [本头文件的接口列表](asc_std_concepts.md)
