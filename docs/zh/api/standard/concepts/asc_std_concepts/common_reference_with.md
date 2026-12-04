# asc::std::common_reference_with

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

两个类型的值能否转换为同一种公共引用类型。交换两个模板参数后，得到的公共引用类型必须相同。

标准语义参考：[cppreference `concepts`](https://en.cppreference.com/w/cpp/header/concepts)。

## 声明

C++17 中的变量模板

```cpp
namespace asc::std {
template <class T, class U>
inline constexpr bool common_reference_with = __common_reference_with_impl<T, U>;
}
```

C++20 中的概念

```cpp
namespace asc::std {
template <class T, class U>
concept common_reference_with = same_as<common_reference_t<T, U>, common_reference_t<U, T>> &&
    convertible_to<T, common_reference_t<T, U>> && convertible_to<U, common_reference_t<T, U>>;
}
```

T 和 U 是要用同一种引用或值来表示的两个类型；请保留实际的引用及 const 限定。

## 约束说明

- common_reference_t<T,U>与common_reference_t<U,T>须相同，且T和U都可转换为该公共引用类型。

## 调用示例

单核调用时，`out` 至少容纳 3 个 `int`。int& 和 const int& 都能转为 const int&。int& 与 int* 没有共同表示。最后一组可以用 const int* 表示同一指针值。预期写入 `[1, 0, 1]`。

```cpp
#include <asc/std/concepts>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_concepts_common_reference_with(__gm__ int* out)
{
    out[0] = s::common_reference_with<int&, const int&>;
    out[1] = s::common_reference_with<int&, int*>;
    out[2] = s::common_reference_with<int*&, const int*>;
}
```

## 关联API

- [本头文件的接口列表](asc_std_concepts.md)
