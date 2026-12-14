# asc::std::same_as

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

判断两个模板实参是否为完全相同的类型，包括其引用、const 和 volatile 限定。

标准语义参考：[cppreference `concepts`](https://en.cppreference.com/w/cpp/header/concepts)。

## 声明

C++17 中的变量模板

```cpp
namespace asc::std {
template <class T, class U>
inline constexpr bool same_as = is_same_v<T, U> && is_same_v<U, T>;
}
```

C++20 中的概念

```cpp
namespace asc::std {
template <class T, class U>
concept same_as = is_same_v<T, U> && is_same_v<U, T>;
}
```

T 和 U 是要一起检查的两个类型，可分别带 const、volatile 或引用限定。

## 约束说明

- is_same_v<T,U>与is_same_v<U,T>均为true，要求两类型完全相同。

## 调用示例

### SIMT 编程：使用一致的标签类型归并

一维网格逐项处理两组整数数据。泛型处理函数在编译期检查其操作对该实例类型成立，内核写回每项计算结果。

```cpp
#include <asc/std/concepts>

namespace concept_same_as {
template<class T>
CANN_ASC_STL_API T select(T x, T y)
{
    static_assert(asc::std::same_as<T, int>);
    return x < y ? x : y;
}
}

__global__ void apply_same_as(const int* left, const int* right,
                          int* result, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i < count) {
        result[i] = concept_same_as::select(left[i], right[i]);
    }
}
```

## 关联API

- [本头文件的接口列表](asc_std_concepts.md)
