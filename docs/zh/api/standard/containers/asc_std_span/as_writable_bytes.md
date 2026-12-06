# asc::std::as_writable_bytes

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

`asc::std::as_writable_bytes`把可写span转换为可写字节视图而不拥有存储。

标准语义参考：[cppreference `span`](https://en.cppreference.com/w/cpp/header/span)。

## 函数原型

```cpp
namespace asc::std {
template<class T, size_t Extent>
constexpr auto as_writable_bytes(span<T, Extent> value) noexcept
    -> span<byte, Extent == dynamic_extent ? dynamic_extent : Extent * sizeof(T)>;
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
| `value` | 输入 | 待转换的源span；其元素存储被重解释为可写字节（`span<byte>`），通过字节视图写入即修改源元素。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `span<byte, N>` | 字节视图与输入共享存储，长度为 `value.size_bytes()`。 |

## 约束说明

参数 `value` 可以是固定或动态长度的视图。固定长度时，返回类型中的 `N` 为 `Extent * sizeof(T)`；动态长度时为 `dynamic_extent`。底层数组须在使用字节视图期间保持有效。 元素必须可写，不能是 `const` 或 `volatile`。

## 调用示例

单核调用时，`out` 至少容纳 4 个 `int`。输入 span 的元素须可写；视图对象本身可加 const。固定长度和动态长度的结果各改一个字节，原数组变为 255、0。零长尾段仍是合法的可写字节视图。预期写入 `[255, 0, 2, 1]`。

```cpp
#include <asc/std/span>
#include <asc/std/type_traits>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_span_as_writable_bytes(__gm__ int* out)
{
    unsigned char input[] = {0x11, 0x22};
    s::span<unsigned char, 2> fixed(input);
    s::span<unsigned char> dynamic = fixed;
    const auto fixed_copy = fixed;
    auto bytes = s::as_writable_bytes(fixed_copy);
    auto runtime_bytes = s::as_writable_bytes(dynamic);
    static_assert(s::is_same_v<decltype(bytes), s::span<s::byte, 2>>);
    static_assert(s::is_same_v<decltype(runtime_bytes), s::span<s::byte>>);
    bytes.front() = s::byte{0xff};
    runtime_bytes.back() = s::byte{0};
    out[0] = input[0];
    out[1] = input[1];
    out[2] = bytes.size();
    out[3] = s::as_writable_bytes(dynamic.last(0)).empty();
}
```

## 关联API

- [本头文件的接口列表](asc_std_span.md)
