# asc::std::compare_partial_order_fallback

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

头文件路径为：`<asc/std/compare>`。

`asc::std::compare_partial_order_fallback`是比较函数对象类型；构造对象后可调用，优先使用可用的三路比较，否则根据`==`和`<`合成`asc::std::partial_ordering`。

标准语义参考：[cppreference `compare`](https://en.cppreference.com/w/cpp/header/compare)。

## 声明

以默认构造的函数对象比较两个值，例如 `compare_partial_order_fallback{}(left, right)`。

```cpp
namespace asc::std {
struct compare_partial_order_fallback {
    template <class T, class U>
    [[nodiscard]] constexpr partial_ordering operator()(T&& left, U&& right) const;
};
} // namespace asc::std
```

## 参数说明

两个参数都是转发引用。`T` 和 `U` 分别由第一个操作数 `left` 和第二个操作数 `right` 推导，可以不同。比较方向是 `left` 相对于 `right`。

## 返回值说明

返回 `partial_ordering`。结果可与该类型的 `less`、`equivalent`、`greater`、`unordered` 比较。

## 约束说明

在 C++17 中，比较器使用元素的普通比较运算符。在 C++20 中先检查两种实参类型是否可做三路比较，如果可以，就把三路比较结果映射为此接口指定的类别。普通比较路径先判断 left < right，再判断 right < left，最后判断 left == right，依次对应 less、greater、equivalent。若三项都为假，得到 unordered。

## 调用示例

单核调用时，`out` 至少容纳 5 个 `int`。构造比较对象后传两个值。ticket 只提供 == 和 <，两者按 key 判断，label 不参与，因此 key 同为 2 时得到 equivalent。C++20 中 ranked 提供返回 partial_ordering 的 <=>；C++17 使用普通关系运算。NaN 与 1 的比较得到 unordered。预期写入 `[1, 1, 1, 1, 1]`。

```cpp
#include <asc/std/compare>

namespace s = asc::std;

struct ticket {
    int key;
    int label;
    friend CANN_ASC_STL_API bool operator==(ticket a, ticket b) { return a.key == b.key; }
    friend CANN_ASC_STL_API bool operator<(ticket a, ticket b) { return a.key < b.key; }
};
#if __cplusplus >= 202002L
struct ranked {
    int key;
    friend CANN_ASC_STL_API s::partial_ordering operator<=>(ranked a, ranked b)
    {
        using O = s::partial_ordering;
        return a.key < b.key ? O::less : a.key > b.key ? O::greater : O::equivalent;
    }
};
#endif

extern "C" __global__ __vector__ void example_compare_compare_partial_order_fallback(__gm__ int* out)
{
    const s::compare_partial_order_fallback cmp{};
    ticket left{2, 7}, same{2, 8};
    out[0] = cmp(left, ticket{4, 1}) == s::partial_ordering::less;
    out[1] = cmp(left, same) == s::partial_ordering::equivalent;
    out[2] = cmp(ticket{5, 0}, left) == s::partial_ordering::greater;
#if __cplusplus >= 202002L
    out[3] = cmp(ranked{5}, ranked{2}) == s::partial_ordering::greater;
#else
    out[3] = cmp(ticket{5, 0}, left) == s::partial_ordering::greater;
#endif
    const float nan = __builtin_nanf("");
    out[4] = cmp(nan, 1.0F) == s::partial_ordering::unordered;
}
```

## 关联API

- [本头文件的接口列表](asc_std_compare.md)
