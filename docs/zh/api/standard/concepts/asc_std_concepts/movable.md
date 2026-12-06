# asc::std::movable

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

判断一个对象是否可以移动构造、移动赋值并与同类型对象交换。

标准语义参考：[cppreference `concepts`](https://en.cppreference.com/w/cpp/header/concepts)。

## 声明

C++17 中的变量模板

```cpp
namespace asc::std {
template <class T>
inline constexpr bool movable = __movable_impl<T>;
}
```

C++20 中的概念

```cpp
namespace asc::std {
template <class T>
concept movable = is_object_v<T> && move_constructible<T> && assignable_from<T&, T> && swappable<T>;
}
```

T 是待检查的类型。可以传入对象类型、引用类型或带 const、volatile 限定的类型。

## 约束说明

- T须为对象类型，满足`move_constructible<T>`、assignable_from<T&,T>和`swappable<T>`。

## 调用示例

单核调用时，`out` 至少容纳 3 个 `int`。Handle 是可移动构造、赋值和交换的对象，允许它删除复制操作。const int 无法赋值，int& 属于引用而不是对象类型。预期写入 `[1, 0, 0]`。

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

extern "C" __global__ __vector__ void example_concepts_movable(__gm__ int* out)
{
    out[0] = s::movable<Handle>;
    out[1] = s::movable<const int>;
    out[2] = s::movable<int&>;
}
```

## 关联API

- [本头文件的接口列表](asc_std_concepts.md)
