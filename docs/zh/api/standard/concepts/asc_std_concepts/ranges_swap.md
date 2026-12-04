# asc::std::ranges::swap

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

`asc::std::ranges::swap`是交换两个值的定制点对象：优先ADL发现的`swap`，其次等长数组逐元素交换，再次用`exchange`做移动交换。

标准语义参考：[cppreference `concepts`](https://en.cppreference.com/w/cpp/header/concepts)。

## 声明

在 `asc::std::ranges` 命名空间中，`swap` 是一个可调用对象。调用 `swap(left, right)` 会修改两个参数，返回类型为 `void`。

```cpp
namespace asc::std::ranges {
inline constexpr __swap_detail::__fn swap{};
}
```

若类型所在的命名空间提供了适用的 `swap`，则把两个参数转发给它。数组参数须为等长的数组引用，元素也必须能交换。其余情形要求两个可修改的同类型左值，支持移动构造和移动赋值。

## 约束说明

- 优先使用ADL可找到的swap；参数是否可用及异常规格按该自定义调用判断。
- 其次支持等长数组逐元素交换；最后对可移动构造、可从右值赋值的同类型左值使用移动交换。
- 参与的对象须在整个调用期间有效；交换不会延长其生命周期，异常规格取决于被选中的实际操作。

## 调用示例

单核调用时，`out` 至少容纳 9 个 `int`。同一调用名称处理三种输入。两个 int 交换值，等长数组交换每个位置，Box 则找到与类型位于同一命名空间的 swap。最后写出的标志 1 表明调用了 Box 的定制版本。预期写入 `[2, 1, 5, 6, 3, 4, 8, 7, 1]`。

```cpp
#include <asc/std/concepts>

namespace s = asc::std;

namespace swap_demo {
struct Box { int value; bool used_custom_swap = false; };
CANN_ASC_STL_API void swap(Box& a, Box& b) noexcept
{
    int saved = a.value;
    a.value = b.value;
    b.value = saved;
    a.used_custom_swap = b.used_custom_swap = true;
}
}

extern "C" __global__ __vector__ void example_concepts_ranges_swap(__gm__ int* out)
{
    int a = 1, b = 2;
    s::ranges::swap(a, b);
    int first[] = {3, 4}, second[] = {5, 6};
    s::ranges::swap(first, second);
    swap_demo::Box left{7}, right{8};
    s::ranges::swap(left, right);
    out[0] = a;
    out[1] = b;
    out[2] = first[0];
    out[3] = first[1];
    out[4] = second[0];
    out[5] = second[1];
    out[6] = left.value;
    out[7] = right.value;
    out[8] = left.used_custom_swap;
}
```

## 关联API

- [本头文件的接口列表](asc_std_concepts.md)
