# asc::std::dynamic_extent, asc::std::span::extent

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

dynamic_extent 是动态长度标记；extent 是视图类型的静态成员。动态视图的真实长度由每个对象的 size() 提供。

## 声明

```cpp
namespace asc::std {
inline constexpr size_t dynamic_extent = static_cast<size_t>(-1);
}

// span<T, Extent>
static constexpr size_type extent = Extent;
// span<T, dynamic_extent>
static constexpr size_type extent = dynamic_extent;

// Implicit special members of both specializations
constexpr span(const span&) noexcept = default;
constexpr span(span&&) noexcept = default;
constexpr span& operator=(const span&) noexcept = default;
constexpr span& operator=(span&&) noexcept = default;
```

## 约束说明

模板的 Extent=0 表示固定为空。dynamic_extent 为 size_t 的最大值，不能将这个标记当作所指内存的元素数。复制视图或者给视图赋值会复制地址及其长度信息，原有数组决定元素寿命。

## 调用示例

单核调用时，`out` 至少容纳 7 个 `int`。两个等长数组上的视图具有相同静态类型。动态视图先复制，再以左值和右值赋值；每次重绑都检查底层地址和当前长度。固定长度视图赋值也可换到另一个同长度数组。 固定长度视图也分别经过复制构造、移动构造和移动赋值，最终仍指向原数组。预期写入 `[1, 1, 1, 1, 1, 1, 1]`。

```cpp
#include <asc/std/span>
#include <asc/std/type_traits>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_span_dynamic_extent(__gm__ int* out)
{
    int a[] = {2, 3};
    int b[] = {7, 11};
    s::span<int, 2> fixed(a);
    s::span<int> first(fixed);
    s::span<int> another(b, 1);
    s::span<int> copied(first);
    out[0] = decltype(fixed)::extent == 2;
    out[1] = decltype(copied)::extent == static_cast<s::size_t>(-1);
    out[2] = s::span<int, 0>::extent == 0;
    s::span<int> moved(static_cast<s::span<int>&&>(copied));
    out[3] = moved.data() == a && moved.size() == 2;
    auto& target = (copied = another);
    out[4] = &target == &copied && copied.size() == 1 && copied.data() == b;
    copied = s::span<int>(a, 2);
    out[5] = copied.size() == 2 && copied.back() == 3;
    s::span<int, 2> second(b);
    second = fixed;
    s::span<int, 2> fixed_copy(second);
    s::span<int, 2> fixed_move(static_cast<s::span<int, 2>&&>(fixed_copy));
    fixed_copy = static_cast<s::span<int, 2>&&>(fixed_move);
    out[6] = second.data() == a && second.size() == 2 && fixed_copy.data() == a && fixed_copy.size() == 2;
}
```

## 关联API

- [asc::std::span](span.md)
- [本头文件的接口列表](asc_std_span.md)
