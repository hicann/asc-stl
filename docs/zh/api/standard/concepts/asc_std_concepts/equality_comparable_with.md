# asc::std::equality_comparable_with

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

判断两种类型的值能否互相比较相等或不等，还要求各自以及它们的公共引用可作相等比较。

标准语义参考：[cppreference `concepts`](https://en.cppreference.com/w/cpp/header/concepts)。

## 声明

C++17 中的变量模板

```cpp
namespace asc::std {
template <class T, class U>
inline constexpr bool equality_comparable_with = __equality_comparable_with_impl<T, U>;
}
```

C++20 中的概念

```cpp
namespace asc::std {
template <class T, class U>
concept equality_comparable_with = equality_comparable<T> && equality_comparable<U> &&
    common_reference_with<__make_const_lvalue_ref<T>, __make_const_lvalue_ref<U>> &&
    equality_comparable<common_reference_t<__make_const_lvalue_ref<T>, __make_const_lvalue_ref<U>>> &&
    __weakly_equality_comparable_with<T, U>;
}
```

T 和 U 是要一起检查的两个类型，可分别带 const、volatile 或引用限定。

## 约束说明

- 两类型各自可相等比较，const左值具有兼容且可相等比较的公共引用，并支持两个方向的跨类型==与!=。

## 调用示例

### SIMT 编程：比对宽标签与紧凑标签

一维网格逐项处理两组整数数据。泛型处理函数在编译期检查其操作对该实例类型成立，内核写回每项计算结果。 示例中所有窄格式值均位于 short 的表示范围内。

```cpp
#include <asc/std/concepts>

namespace concept_equality_comparable_with {
template<class T>
CANN_ASC_STL_API T select(T x, T y)
{
    static_assert(asc::std::equality_comparable_with<T, short>);
    return x == static_cast<short>(y) ? 1 : 0;
}
}

__global__ void apply_equality_comparable_with(const int* left, const int* right,
                          int* result, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i < count) {
        result[i] = concept_equality_comparable_with::select(left[i], right[i]);
    }
}
```

## 关联API

- [本头文件的接口列表](asc_std_concepts.md)
