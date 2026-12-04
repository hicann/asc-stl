# asc::std::different_from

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

忽略引用和顶层 const、volatile 后，判断两个类型是否不同。

标准语义参考：[cppreference `concepts`](https://en.cppreference.com/w/cpp/header/concepts)。

## 声明

C++17 中的变量模板

```cpp
namespace asc::std {
template <class T, class U>
inline constexpr bool different_from = !same_as<remove_cvref_t<T>, remove_cvref_t<U>>;
}
```

C++20 中的概念

```cpp
namespace asc::std {
template <class T, class U>
concept different_from = !same_as<remove_cvref_t<T>, remove_cvref_t<U>>;
}
```

T 和 U 是要比较的两个类型。此 ASC-STL 扩展先移除引用和顶层限定，再检查是否为不同类型。

## 约束说明

- 移除两类型的引用和cv限定后，两者不满足same_as；例如int与const int&不是不同的基础类型。

## 调用示例

单核调用时，`out` 至少容纳 3 个 `int`。先去掉引用和类型本身的 const、volatile，再比较。第二组都变成 int，结果为假；第三组的 const 修饰所指对象，去掉外层限定后仍然不同。预期写入 `[1, 0, 1]`。

```cpp
#include <asc/std/concepts>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_concepts_different_from(__gm__ int* out)
{
    out[0] = s::different_from<int, long>;
    out[1] = s::different_from<const int&, int&&>;
    out[2] = s::different_from<int*, const int*>;
}
```

## 关联API

- [本头文件的接口列表](asc_std_concepts.md)
