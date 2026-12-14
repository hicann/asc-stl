# asc::std::common_with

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

两个类型能否转换为同一个公共值类型，并且也有相容的公共引用类型。

标准语义参考：[cppreference `concepts`](https://en.cppreference.com/w/cpp/header/concepts)。

## 声明

C++17 中的变量模板

```cpp
namespace asc::std {
template <class T, class U>
inline constexpr bool common_with = __common_with_impl<T, U>;
}
```

C++20 中的概念

```cpp
namespace asc::std {
template <class T, class U>
concept common_with = same_as<common_type_t<T, U>, common_type_t<U, T>> &&
    requires {
        static_cast<common_type_t<T, U>>(::asc::std::declval<T>());
        static_cast<common_type_t<T, U>>(::asc::std::declval<U>());
    } && common_reference_with<add_lvalue_reference_t<const T>, add_lvalue_reference_t<const U>> &&
    common_reference_with<add_lvalue_reference_t<common_type_t<T, U>>,
        common_reference_t<add_lvalue_reference_t<const T>, add_lvalue_reference_t<const U>>>;
}
```

T 和 U 是两个待转换的类型。检查二者能否共享一个公共类型及相应的公共引用。

## 约束说明

- 两个方向的common_type须相同，T与U都能显式转换到该公共类型；两者const左值引用须具有兼容公共引用，该引用也须与公共值类型的左值引用兼容。

## 调用示例

### SIMT 编程：为双输入特征选择累加类型

一维网格逐项处理两组整数数据。泛型处理函数在编译期检查其操作对该实例类型成立，内核写回每项计算结果。 示例中所有窄格式值均位于 short 的表示范围内。

```cpp
#include <asc/std/concepts>
#include <asc/std/type_traits>

namespace concept_common_with {
template<class T>
CANN_ASC_STL_API T select(T x, T y)
{
    static_assert(asc::std::common_with<T, short>);
    using Acc = asc::std::common_type_t<T, short>;
    return static_cast<Acc>(x) + static_cast<short>(y);
}
}

__global__ void apply_common_with(const int* left, const int* right,
                          int* result, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i < count) {
        result[i] = concept_common_with::select(left[i], right[i]);
    }
}
```

## 关联API

- [本头文件的接口列表](asc_std_concepts.md)
