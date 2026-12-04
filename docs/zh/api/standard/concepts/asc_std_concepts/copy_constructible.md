# asc::std::copy_constructible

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

判断能否从同类型的对象复制构造新对象。来源可以是普通左值、常量左值或常量右值，还须满足移动构造条件。

标准语义参考：[cppreference `concepts`](https://en.cppreference.com/w/cpp/header/concepts)。

## 声明

C++17 中的变量模板

```cpp
namespace asc::std {
template <class T>
inline constexpr bool copy_constructible = __copy_constructible_impl<T>;
}
```

C++20 中的概念

```cpp
namespace asc::std {
template <class T>
concept copy_constructible =
    move_constructible<T> && constructible_from<T, T&> && convertible_to<T&, T> && constructible_from<T, const T&> &&
    convertible_to<const T&, T> && constructible_from<T, const T> && convertible_to<const T, T>;
}
```

T 是待检查的类型。可以传入对象类型、引用类型或带 const、volatile 限定的类型。

## 约束说明

- T须可移动构造，并且能分别由T&、const T&和const T构造及隐式转换；复制构造须保留来源值。

## 调用示例

单核调用时，`out` 至少容纳 3 个 `int`。int 与 const int 都可从已有对象构造副本。Handle 只允许移动，复制构造函数已删除。预期写入 `[1, 0, 1]`。

```cpp
#include <asc/std/concepts>

namespace s = asc::std;

struct Handle {
    Handle() = default;
    Handle(Handle&&) = default;
    Handle& operator=(Handle&&) = default;
    Handle(const Handle&) = delete;
    Handle& operator=(const Handle&) = delete;
};

extern "C" __global__ __vector__ void example_concepts_copy_constructible(__gm__ int* out)
{
    out[0] = s::copy_constructible<int>;
    out[1] = s::copy_constructible<Handle>;
    out[2] = s::copy_constructible<const int>;
}
```

## 关联API

- [本头文件的接口列表](asc_std_concepts.md)
