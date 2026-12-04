# asc::std::array — `value_type`, `size_type`, `difference_type`, `reference`, `const_reference`, `pointer`, `const_pointer`, `iterator`, `const_iterator`, `reverse_iterator`, `const_reverse_iterator`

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

普通数组和零长度数组都有这 11 个类型别名。size_type 表示元素个数，difference_type 表示同一非空数组中两个迭代器之间的有符号距离。可写迭代器是指向 T 的指针，只读迭代器给 T 加上 const。两种反向迭代器分别包装对应的正向指针。

## 声明

```cpp
using value_type = T;
using size_type = size_t;
using difference_type = ptrdiff_t;
using reference = T&;
using const_reference = const T&;
using pointer = T*;
using const_pointer = const T*;
using iterator = pointer;
using const_iterator = const_pointer;
using reverse_iterator = asc::std::reverse_iterator<iterator>;
using const_reverse_iterator = asc::std::reverse_iterator<const_iterator>;
```

## 约束说明

空数组同样可以使用上述类型名，但没有可供解引用的元素。

## 调用示例

单个 AI Core 执行，out 指向全局内存中 8 个可写 int。前六项逐组核对 int 的 11 个类型别名。最后两项说明元素本身的 volatile 限定会保留，零长度特化的只读迭代器类型也相同。预期输出为 `[1, 1, 1, 1, 1, 1, 1, 1]`。

```cpp
#include <asc/std/array>
#include <asc/std/type_traits>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_array_array_member_types(__gm__ int* out)
{
    using A = s::array<int, 3>;
    using V = s::array<volatile int, 1>;
    using Z = s::array<int, 0>;
    out[0] = s::is_same_v<A::value_type, int>;
    out[1] = s::is_same_v<A::size_type, s::size_t> && s::is_same_v<A::difference_type, s::ptrdiff_t>;
    out[2] = s::is_same_v<A::reference, int&> && s::is_same_v<A::const_reference, const int&>;
    out[3] = s::is_same_v<A::pointer, int*> && s::is_same_v<A::const_pointer, const int*>;
    out[4] = s::is_same_v<A::iterator, int*> && s::is_same_v<A::const_iterator, const int*>;
    out[5] = s::is_same_v<A::reverse_iterator, s::reverse_iterator<int*>> &&
             s::is_same_v<A::const_reverse_iterator, s::reverse_iterator<const int*>>;
    out[6] = s::is_same_v<V::reference, volatile int&> && s::is_same_v<V::const_pointer, const volatile int*>;
    out[7] = s::is_same_v<Z::const_iterator, A::const_iterator>;
}
```

## 关联API

- [本头文件的接口列表](asc_std_array.md)
