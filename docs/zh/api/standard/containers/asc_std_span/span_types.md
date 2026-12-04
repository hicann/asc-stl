# asc::std::span 的成员类型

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

这些类型别名用于描述元素、元素数量、指针及遍历方式，固定长度与动态长度的成员表略有不同。

## 声明

```cpp
using element_type = T;
using value_type = remove_const_t<T>;
using size_type = size_t;
using difference_type = ptrdiff_t;
using pointer = T*;
using reference = T&;
using iterator = pointer;
using reverse_iterator = asc::std::reverse_iterator<iterator>;
```

仅固定长度模板另外声明：

```cpp
using const_pointer = const T*;
using const_reference = const T&;
```

## 约束说明

只读元素使用 span<const T>。把视图对象本身声明为 const，仍可通过 span<int> 的引用修改底层 int。此实现的 value_type 只移除 const，保留 volatile。

## 调用示例

单核调用时，`out` 至少容纳 8 个 `int`。分别检查元素类型、value_type 的 cv 处理、大小类型、指针、引用、固定长度的只读别名及两种方向的迭代器。每个 bool 写为 1 表示类型与列出的声明一致。预期写入 `[1, 1, 1, 1, 1, 1, 1, 1]`。

```cpp
#include <asc/std/span>
#include <asc/std/type_traits>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_span_span_types(__gm__ int* out)
{
    using F = s::span<int, 2>;
    using D = s::span<const int>;
    out[0] = s::is_same_v<F::element_type, int> && s::is_same_v<D::element_type, const int>;
    out[1] = s::is_same_v<D::value_type, int> && s::is_same_v<s::span<volatile int>::value_type, volatile int>;
    out[2] = s::is_same_v<F::size_type, s::size_t> && s::is_same_v<D::difference_type, s::ptrdiff_t>;
    out[3] = s::is_same_v<F::pointer, int*> && s::is_same_v<D::pointer, const int*>;
    out[4] = s::is_same_v<F::reference, int&> && s::is_same_v<D::reference, const int&>;
    out[5] = s::is_same_v<F::const_pointer, const int*> && s::is_same_v<F::const_reference, const int&>;
    out[6] = s::is_same_v<F::iterator, int*> && s::is_same_v<D::iterator, const int*>;
    out[7] = s::is_same_v<F::reverse_iterator, s::reverse_iterator<int*>>;
}
```

## 关联API

- [asc::std::span](span.md)
- [本头文件的接口列表](asc_std_span.md)
