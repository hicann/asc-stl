# asc::std::as_bytes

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

`asc::std::as_bytes`把span转换为只读字节视图而不拥有存储。

标准语义参考：[cppreference `span`](https://en.cppreference.com/w/cpp/header/span)。

## 函数原型

```cpp
namespace asc::std {
template<class T, size_t Extent>
constexpr auto as_bytes(span<T, Extent> value) noexcept
    -> span<const byte, Extent == dynamic_extent ? dynamic_extent : Extent * sizeof(T)>;
}
```

## 参数说明

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `T` | span的元素类型；字节视图长度按元素个数与sizeof(T)计算。 |
| `Extent` | span的编译期元素数量；为dynamic_extent时字节视图长度也为动态。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入 | 待转换的源span；其元素存储被重解释为只读字节（`span<const byte>`），不复制元素。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `span<const byte, N>` | 字节视图与输入共享存储，长度为 `value.size_bytes()`。 |

## 约束说明

参数 `value` 可以是固定或动态长度的视图。固定长度时，返回类型中的 `N` 为 `Extent * sizeof(T)`；动态长度时为 `dynamic_extent`。底层数组须在使用字节视图期间保持有效。 支持只读或可写的源元素；元素不能是 `volatile`。

## 调用示例

单核调用时，`out` 至少容纳 5 个 `int`。输入可以是只读或可写的 span，返回的字节始终只读。三个 unsigned char 各占一字节，不受字节序影响；修改原数组后字节视图同步显示 126。两个 int 的结果长度为 2×sizeof(int)，零长视图得到零字节。预期写入 `[0, 255, 126, 1, 1]`。

```cpp
#include <asc/std/span>
#include <asc/std/type_traits>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_span_as_bytes(__gm__ int* out)
{
    unsigned char input[] = {0x00, 0x5a, 0xff};
    s::span<const unsigned char, 3> fixed(input);
    s::span<unsigned char> dynamic(input);
    auto bytes = s::as_bytes(fixed);
    auto runtime_bytes = s::as_bytes(dynamic);
    static_assert(s::is_same_v<decltype(bytes), s::span<const s::byte, 3>>);
    static_assert(s::is_same_v<decltype(runtime_bytes), s::span<const s::byte>>);
    out[0] = s::to_integer<int>(bytes.front());
    out[1] = s::to_integer<int>(bytes.back());
    input[1] = 0x7e;
    out[2] = s::to_integer<int>(runtime_bytes[1]);
    int words[2]{};
    out[3] = s::as_bytes(s::span<int, 2>(words)).size() == 2 * sizeof(int);
    out[4] = s::as_bytes(dynamic.first(0)).empty();
}
```

## 关联API

- [本头文件的接口列表](asc_std_span.md)
