# asc::std::span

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

头文件路径为：`<asc/std/span>`。

`asc::std::span`以非拥有方式观察一段连续元素。

标准语义参考：[cppreference `span`](https://en.cppreference.com/w/cpp/header/span)。

## 声明

```cpp
namespace asc::std {
template<class T, size_t Extent = dynamic_extent> class span;
} // namespace asc::std
```

## 约束说明

- C++17和C++20均支持指针或连续迭代器与数量、连续迭代器与有大小的哨兵、数组、其他兼容span，以及连续且有大小的range构造。
- 迭代器或range的元素引用须能转换到`T`对应的元素类型；构造可写span时不能去掉元素的`const`，也不能按数组方式将派生类元素转换成基类元素。
- 非借用range须为左值，或者span的元素类型为`const`。span不拥有数据，原始元素在整个访问期间须保持有效。
- 固定extent须与输入数量一致。数组和固定span的静态extent不匹配时不参与构造；动态数量和range数量由调用方保证正确。
- 与数量可转换的第二实参按数量处理；异型哨兵须支持与迭代器的双向距离运算。
- AI Core SIMD编程中，元素指针或range须可表示为标准普通指针；此接口不增加GM/UB地址空间指针转换。
- 动态 extent 的模板切片要求运行时长度满足边界。对于 `first<Count>()` 和 `last<Count>()`，`Count` 不得大于 `size()`。对于 `subspan<Offset, Count>()`，`Offset` 不得大于 `size()`，且显式指定的 `Count` 不得大于 `size()` 减去 `Offset`。

## 关键特性说明

Host C++20 支持从系统标准库的连续范围构造视图，例如左值 `std::vector<T>`。

C++17和C++20均提供类模板实参推导。内建数组和`asc::std::array`推导固定extent，泛型连续range推导动态extent。迭代器加整数常量类计数时，计数对象的常量值可用于推导固定extent；普通运行时数量保持动态extent。这些库接口的可用性不要求启用C++26语言模式。

两种特化均可复制和赋值。下表列出本页 Kernel 所用构造参数。It 指向连续元素；End 是能与 It 求距离的结束标记。

| 构造形式 | 参数和条件 |
| --- | --- |
| `span()` | 动态长度和固定长度 0 可以默认构造。 |
| `span(It first, size_type count)` | 从 first 开始观察 count 个元素；固定视图要求 count 等于 Extent。 |
| `span(U* first, V* last)` | 固定长度的双指针构造。两指针须属于同一数组（允许尾后），距离必须等于 `Extent`。 |
| `span(It first, End last)` | 用 [first,last) 的距离确定长度；固定视图的两指针形式有独立重载，非双指针的结束标记形式是 explicit。 |
| `span(U (&a)[N])` | 内置数组；保留元素的 const 限定。 |
| `span(array<U,N>& a), span(const array<U,N>& a)` | 分别处理可写和只读数组，固定视图须匹配 N。 |
| `span(const span<U,N>& other)` | 元素指针类型须兼容。动态来源转换为固定视图时，调用者保证长度相等。 |
| `span(Range&& range)` | 连续且有大小的范围。固定视图的范围构造为 explicit。临时非借用范围只允许只读元素，仍须确保底层对象存活。 |

## 调用示例

单核调用时，`out` 至少容纳 18 个 `int`。四个 int 的原生数组可通过数组引用、首指针与个数、首尾指针、首指针与自定义终点或连续范围构造视图。array 的可写和常量形式保留元素访问权限。固定长度和动态长度的 span 可查看同一存储，写入 6 后，readonly[1] 也读到 6。first、last、subspan 可用模板参数或运行时长度；偏移为 4 时只可取空尾段。视图与原始数组须在访问时均有效。 第 13 个输出也验证了从内建数组构造动态视图，以及由固定视图得到同样长度的只读视图。预期写入 `[6, 1, 1, 12, 30, 30, 1, 12, 14, 13, 4, 1, 1, 12, 1, 1, 1, 13]`。

```cpp
#include <asc/std/span>
#include <asc/std/array>
#include <asc/std/ranges>

namespace s = asc::std;

struct stop {
    int* p;
    friend CANN_ASC_STL_API bool operator==(int* it, stop s) { return it == s.p; }
    friend CANN_ASC_STL_API bool operator==(stop s, int* it) { return it == s.p; }
    friend CANN_ASC_STL_API bool operator!=(int* it, stop s) { return !(it == s); }
    friend CANN_ASC_STL_API bool operator!=(stop s, int* it) { return !(s == it); }
    friend CANN_ASC_STL_API s::ptrdiff_t operator-(stop s, int* it) { return s.p - it; }
    friend CANN_ASC_STL_API s::ptrdiff_t operator-(int* it, stop s) { return it - s.p; }
};

extern "C" __global__ __vector__ void example_span_span(__gm__ int* out)
{
    int raw[] = {3, 5, 7, 9};
    s::array<int, 4> box{{11, 13, 17, 19}};
    const auto& read = box;
    s::span fixed(raw);
    s::span<int> dynamic_array(raw);
    s::span<const int, 4> const_fixed(fixed);
    s::span<int> dynamic = fixed;
    s::span<const int, 4> readonly(dynamic);
    s::span counted(raw + 0, s::integral_constant<s::size_t, 4>{});
    s::span<int> from_count(raw + 0, 4);
    s::span<int, 4> fixed_pair(raw + 0, raw + 4);
    s::span pair(raw + 0, raw + 4);
    s::span from_box(box);
    s::span from_const_box(read);
    s::span<int> dyn_box(box);
    s::span<const int> dyn_const_box(read);
    s::ranges::subrange<int*> range(raw + 0, raw + 4);
    s::span range_view(range);
    s::span<int, 4> fixed_range(range);
    s::span<int, 4> fixed_stop(raw + 0, stop{raw + 4});
    s::span<int> dynamic_stop(raw + 0, stop{raw + 4});
    s::span<int, 0> zero;
    s::span<int> empty;
    fixed[1] = 6;
    out[0] = readonly[1];
    out[1] = decltype(fixed)::extent == 4 && decltype(counted)::extent == 4;
    out[2] = decltype(pair)::extent == s::dynamic_extent && range_view.size() == 4;
    out[3] = fixed_pair.front() + from_count.back();
    out[4] = from_box.front() + from_const_box.back();
    out[5] = dyn_box.front() + dyn_const_box.back();
    out[6] = fixed_range.data() == raw && fixed_stop.end() == raw + 4 && dynamic_stop.size() == 4;
    out[7] = fixed.first<2>().back() + dynamic.first(2).back();
    out[8] = dynamic.last<2>().front() + fixed.last(2).front();
    out[9] = fixed.subspan<1, 2>().back() + dynamic.subspan(1, 2).front();
    out[10] = dynamic.subspan<2>().size() + fixed.subspan(2).size();
    out[11] = fixed.subspan<4>().empty() && dynamic.subspan(4, 0).empty();
    out[12] = zero.empty() && empty.empty() && dynamic_array.size() == 4 && const_fixed.data() == raw;
    out[13] = *fixed.rbegin() + *dynamic.begin();
    out[14] = fixed.rend().base() == raw && dynamic.size_bytes() == sizeof(raw);
    out[15] = dynamic.first<0>().empty() && fixed.first(0).empty();
    out[16] = fixed.last<0>().empty() && dynamic.last(0).empty();
    out[17] = dynamic.subspan<1, 2>()[0] + fixed.subspan(1, 2)[1];
}
```

## 关联API

- [本头文件的接口列表](asc_std_span.md)

[完整使用示例](../../../../../../examples/standard/span_subrange/README.md)。
