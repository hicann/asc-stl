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

### SIMD 编程

从 2 × count 行中提取编号为 1、3、5… 的行，每行 8 个 unsigned。每个核用首尾指针构造一个固定长度的 GM 视图，并在自己的 UB 中用首指针和元素数构造目标视图。span 描述地址与长度，数据搬运由两次 asc_copy 调用完成。输入行依次为 0…7、8…15、16…23、24…31 时，两个核输出 8…15、24…31。

一行启动一个向量核，count 为输出行数。输入、输出使用独立且 32 字节对齐的 GM 缓冲区。

```cpp
#include <asc/std/span>
#include "c_api/asc_simd.h"

__global__ __vector__ void gather_odd_rows(__gm__ unsigned* input, __gm__ unsigned* output, unsigned count)
{
    asc_init();
    const auto row = static_cast<asc::std::size_t>(block_idx);
    if (row >= count) {
        return;
    }
    __gm__ unsigned* first = input + (2 * row + 1) * 8;
    asc::std::span<__gm__ unsigned, 8> src(first, first + 8);
    __ubuf__ unsigned staging[8];
    asc::std::span<__ubuf__ unsigned, 8> buffer(staging, 8);
    asc_copy_gm2ub(buffer.data(), src.data(), buffer.size_bytes());
    asc_sync_notify(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 8 * row, buffer.data(), buffer.size_bytes());
    asc_sync();
}
```

### SIMT 编程

每个线程处理一对区间端点。两个值从输入读入线程私有的 array，用 span 推导出可写的固定长度视图。通过该视图交换逆序端点，再从指向相同存储的只读动态视图写回结果。输入 (8, 2)、(3, 5) 输出 (2, 8)、(3, 5)。

使用一维网格，线程数至少为 `count`。输入输出缓冲区独立，分别容纳上述各组的全部元素。

```cpp
#include <asc/std/span>
#include <asc/std/array>
#include <asc/std/utility>

__global__ void normalize_intervals(const unsigned* input, unsigned* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    asc::std::array<unsigned, 2> endpoints{{input[2 * i], input[2 * i + 1]}};
    asc::std::span bounds(endpoints);
    asc::std::span<const unsigned> read(bounds);
    if (bounds.front() > bounds.back()) {
        asc::std::swap(bounds.front(), bounds.back());
    }
    output[2 * i] = read.front();
    output[2 * i + 1] = read.back();
}
```

### 构造方式与长度

以下示意调用中的类型位于 `asc::std`。设 `raw` 为 `int[4]`，`p` 为指向首元素的 `int*`，`a` 为 `array<int, 4>`。

| 数据来源 | 构造方式 | 结果 |
| --- | --- | --- |
| 内建数组 | `asc::std::span fixed(raw)` | 推导为 `span<int, 4>`。 |
| array 或其只读引用 | `asc::std::span view(a)` | 从可写 array 构造可写视图，从只读 array 构造只读视图。 |
| 首指针与长度 | `asc::std::span view(p, 4)` | 普通计数推导出动态长度。计数为 `asc::std::integral_constant<asc::std::size_t, 4>{}` 时推导为固定长度。 |
| 迭代器与终点 | `asc::std::span view(p, p + 4)` | 可以改用支持距离计算的兼容哨兵。显式固定长度构造时，距离必须等于该长度。 |
| 连续范围 | `asc::std::span view(range)` | 使用满足本页约束的范围，推导为动态视图。 |
| 其他 span | `asc::std::span<const int> read(fixed)` | 保留底层存储，允许增加 const。动态视图转为固定长度时，实际长度须匹配。 |
| 默认构造 | `asc::std::span<int> empty;`、`asc::std::span<int, 0> zero;` | 长度均为 0。 |

## 关联API

- [本头文件的接口列表](asc_std_span.md)

[完整使用示例](../../../../../../examples/standard/span_subrange/README.md)。
