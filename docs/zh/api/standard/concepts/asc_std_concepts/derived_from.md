# asc::std::derived_from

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

判断一个类是否就是指定基类，或是否通过公开且无歧义的继承得到该基类。

标准语义参考：[cppreference `concepts`](https://en.cppreference.com/w/cpp/header/concepts)。

## 声明

C++17 中的变量模板

```cpp
namespace asc::std {
template <class Derived, class Base>
inline constexpr bool derived_from = __derived_from_impl<Derived, Base>;
}
```

C++20 中的概念

```cpp
namespace asc::std {
template <class Derived, class Base>
concept derived_from = is_base_of_v<Base, Derived> && is_convertible_v<const volatile Derived*, const volatile Base*>;
}
```

第一个参数 Derived 是待检查的派生类，第二个参数 Base 是目标基类。

## 约束说明

- `is_base_of_v<Base, Derived>`与`is_convertible_v<const volatile Derived*, const volatile Base*>`须同时成立；对不同类类型要求公有且无歧义的继承。相同的非union类类型可满足该条件，普通整数类型即使相同也不满足。

## 调用示例

### SIMT 编程：通过公共元数据读取通道偏置

一维网格逐项处理两组整数数据。泛型处理函数在编译期检查其操作对该实例类型成立，内核写回每项计算结果。

```cpp
#include <asc/std/concepts>

namespace concept_derived_from {
struct BaseWeights { int value; };
struct KernelWeights : BaseWeights {
    CANN_ASC_STL_API explicit KernelWeights(int bias) : BaseWeights{bias} {}
};

template<class T>
CANN_ASC_STL_API T select(T x, T y)
{
    static_assert(asc::std::derived_from<KernelWeights, BaseWeights>);
    KernelWeights weights{x};
    const BaseWeights& base = weights;
    return base.value + y;
}
}

__global__ void apply_derived_from(const int* left, const int* right,
                          int* result, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i < count) {
        result[i] = concept_derived_from::select(left[i], right[i]);
    }
}
```

## 关联API

- [本头文件的接口列表](asc_std_concepts.md)
