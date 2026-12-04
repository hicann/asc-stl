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

单核调用时，`out` 至少容纳 3 个 `int`。short 和 int 的公共类型是 int。指针与普通整数没有公共类型；int* 与 const int* 则可共用指向只读 int 的指针。预期写入 `[1, 0, 1]`。

```cpp
#include <asc/std/concepts>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_concepts_common_with(__gm__ int* out)
{
    out[0] = s::common_with<short, int>;
    out[1] = s::common_with<int*, int>;
    out[2] = s::common_with<int*, const int*>;
}
```

## 关联API

- [本头文件的接口列表](asc_std_concepts.md)
