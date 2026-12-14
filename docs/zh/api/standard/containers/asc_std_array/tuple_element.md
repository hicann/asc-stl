# asc::std::tuple_element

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

头文件路径为：`<asc/std/array>`、`<asc/std/tuple>`、`<asc/std/utility>`、`<asc/std/complex>`、`<asc/std/ranges>`；须按目标对象类型包含对应头文件。

`asc::std::tuple_element<Index, T>`通过成员类型`type`取得受支持类tuple类型中指定索引处的元素类型。主模板只作声明；各偏特化的有效索引和cv处理如下。

标准语义参考：[cppreference `array`](https://en.cppreference.com/w/cpp/header/array)。

## 声明

### 主模板

```cpp
namespace asc::std {
template<size_t Index, class T> struct tuple_element;
} // namespace asc::std
```

### cv限定类型的偏特化

```cpp
namespace asc::std {
template<size_t Index, class T> struct tuple_element<Index, const T>;
template<size_t Index, class T> struct tuple_element<Index, volatile T>;
template<size_t Index, class T> struct tuple_element<Index, const volatile T>;
} // namespace asc::std
```

通常在未限定类型的元素类型上增加相同的cv限定；元素类型本身为引用时遵循C++引用类型的限定规则。下述`const integer_sequence`和`const subrange`另有专门的偏特化。

### array的偏特化

须包含`<asc/std/array>`；`Index < Size`时，`type`为`T`。

```cpp
namespace asc::std {
template<size_t Index, class T, size_t Size>
struct tuple_element<Index, array<T, Size>>;
} // namespace asc::std
```

### tuple的偏特化

须包含`<asc/std/tuple>`。非空tuple逐项选择第`Index`个类型；空tuple的偏特化不提供`type`。

```cpp
namespace asc::std {
template<size_t Index, class Head, class... Tail>
struct tuple_element<Index, tuple<Head, Tail...>>;
template<class Head, class... Tail>
struct tuple_element<0, tuple<Head, Tail...>>;
template<size_t Index> struct tuple_element<Index, tuple<>>;
} // namespace asc::std
```

### pair的偏特化

须包含`<asc/std/utility>`；索引0的`type`为`T1`，索引1的`type`为`T2`。

```cpp
namespace asc::std {
template<class T1, class T2> struct tuple_element<0, pair<T1, T2>>;
template<class T1, class T2> struct tuple_element<1, pair<T1, T2>>;
} // namespace asc::std
```

### integer_sequence的偏特化

须包含`<asc/std/utility>`；`Index < sizeof...(Values)`时，以下两种形式的`type`均为`T`。`const`作用于序列对象，不使该专门偏特化的结果变为`const T`。

```cpp
namespace asc::std {
template<size_t Index, class T, T... Values>
struct tuple_element<Index, integer_sequence<T, Values...>>;
template<size_t Index, class T, T... Values>
struct tuple_element<Index, const integer_sequence<T, Values...>>;
} // namespace asc::std
```

### complex的偏特化

须包含`<asc/std/complex>`；索引0和1分别对应实部与虚部，`type`均为`T`。该特征不扩大`complex`对象本身支持的成分类型范围。

```cpp
namespace asc::std {
template<size_t Index, class T> struct tuple_element<Index, complex<T>>;
} // namespace asc::std
```

### subrange的偏特化

须包含`<asc/std/ranges>`；索引0的`type`为`Iter`，索引1的`type`为`Sent`。`const subrange`的专门偏特化也返回这两个类型，不额外增加`const`。

```cpp
namespace asc::std {
template<class Iter, class Sent, ranges::subrange_kind Kind>
struct tuple_element<0, ranges::subrange<Iter, Sent, Kind>>;
template<class Iter, class Sent, ranges::subrange_kind Kind>
struct tuple_element<1, ranges::subrange<Iter, Sent, Kind>>;
template<class Iter, class Sent, ranges::subrange_kind Kind>
struct tuple_element<0, const ranges::subrange<Iter, Sent, Kind>>;
template<class Iter, class Sent, ranges::subrange_kind Kind>
struct tuple_element<1, const ranges::subrange<Iter, Sent, Kind>>;
} // namespace asc::std
```

## 约束说明

- `T`须具有对应的`tuple_element`偏特化；主模板本身不提供`type`，引用类型不会自动转为其所引用类型。
- `Index`从0开始，须小于相应类型的元素数量。空array、空tuple和空`integer_sequence`均没有有效元素索引。
- `type`描述元素类型，不是一次元素访问，也不创建或复制对象；若需访问对象元素，应使用相应的`get`接口。
- cv限定通常传播到元素类型；`const integer_sequence`和`const subrange`按上列专门偏特化处理。
- 应包含各类型对应的公开头文件；各对象类型自身的实例化条件仍需满足，例如当前ASC复数对象只支持`complex<float>`。

## 调用示例

### SIMD 编程

源块分为两组，每组两块，描述符的第一项为组号，第二项为组内位置。控制段通过 tuple_element_t 从描述符类型取得位置类型。先输出后一组，再输出前一组，对应块 2、3、0、1。

每块有 8 个相邻的 `unsigned`。启动 4 个核，输入输出均为独立的 32 字节对齐缓冲区，各容纳 32 个元素。

```cpp
#include <asc/std/array>
#include "c_api/asc_simd.h"

__global__ __vector__ void unpack_tile_descriptor(__gm__ unsigned* input, __gm__ unsigned* output)
{
    asc_init();
    constexpr unsigned tile_size = 8;
    const unsigned tile = block_idx;
    using Tile = asc::std::array<unsigned, 2>;
    const Tile position{{1 - tile / 2, tile % 2}};
    using Offset = asc::std::tuple_element_t<1, Tile>;
    const Offset source = position[0] * 2 + position[1];
    __ubuf__ unsigned local[tile_size];
    asc_copy_gm2ub(local, input + source * tile_size, sizeof(local));
    asc_sync_notify(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + tile * tile_size, local, sizeof(local));
    asc_sync();
}
```

### SIMT 编程

每个线程求两个采样值的峰峰值。辅助函数从窗口类型推导返回元素类型，用较大值减较小值。输入 (3, 9)、(8, 2)、(7, 7) 输出 [6, 6, 0]。

按一维网格启动至少 `count` 个线程，输入和输出使用独立缓冲区。

```cpp
#include <asc/std/array>

template <class Window>
CANN_ASC_STL_API asc::std::tuple_element_t<0, Window> amplitude(const Window& w)
{
    return w[0] < w[1] ? w[1] - w[0] : w[0] - w[1];
}

__global__ void peak_to_peak(const unsigned* input, unsigned* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const asc::std::array<unsigned, 2> window{{input[2 * i], input[2 * i + 1]}};
    output[i] = amplitude(window);
}
```

替换窗口类型时，元素类型按对应偏特化推导。例如，`asc::std::tuple_element_t<1, asc::std::pair<unsigned, short>>` 为 `short`。复数的两个分量均为其标量类型，整数序列的元素使用序列的整数类型，子区间的第 0、1 项分别为起点和终点类型。对 `asc::std::tuple<int&>` 加 `const` 后，第 0 项仍为 `int&`。

## 关联API

- [本头文件的接口列表](asc_std_array.md)
