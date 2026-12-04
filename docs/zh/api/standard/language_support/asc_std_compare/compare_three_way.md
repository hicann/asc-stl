# asc::std::compare_three_way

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

`asc::std::compare_three_way`对两个操作数执行三路比较。具有标准比较库的 Host 对算术类型返回原生比较类别。Device 对整数返回 ASC 强序，对浮点数返回 ASC 偏序。

该接口自C++20+ 模式起提供。

标准语义参考：[cppreference `compare`](https://en.cppreference.com/w/cpp/header/compare)。

## 声明

```cpp
namespace asc::std {
struct compare_three_way {
    template<class T, class U>
    constexpr auto operator()(T&& left, U&& right) const;
};
} // namespace asc::std
```

## 参数说明

两个参数都是转发引用。`T` 和 `U` 分别由第一个操作数 `left` 和第二个操作数 `right` 推导，可以不同。比较方向是 `left` 相对于 `right`。

## 返回值说明

在设备上，两个整数的结果类型是 `strong_ordering`。两个算术操作数中只要有一个是浮点数，结果类型就是 `partial_ordering`，遇到 NaN 会返回 `unordered`。其他类型的结果由其 `operator<=>` 决定。

## 约束说明

- 设备上的算术参数按数值比较。用户自定义类型须提供可在当前执行空间调用的 `operator<=>`，其返回值构成本次比较结果。

## 调用示例

单核调用时，`out` 至少容纳 6 个 `int`。需要 C++20。整数比较产生强序，在设备上的浮点比较产生偏序。正负零等价，NaN 与 1 无顺序，所列三种方向都不成立。自定义 rank 给出返回 weak_ordering 的 <=>，直接得到该类型的比较结果。预期写入 `[1, 1, 1, 1, 0, 1]`。

```cpp
#include <asc/std/compare>

namespace s = asc::std;

struct rank {
    int key;
    friend CANN_ASC_STL_API s::weak_ordering operator<=>(rank a, rank b)
    {
        using W = s::weak_ordering;
        return a.key < b.key ? W::less : a.key > b.key ? W::greater : W::equivalent;
    }
};

extern "C" __global__ __vector__ void example_compare_compare_three_way(__gm__ int* out)
{
    const s::compare_three_way cmp{};
    out[0] = cmp(-2, 0) < 0;
    out[1] = cmp(3, 3) == 0;
    out[2] = 0 < cmp(7, 1);
    out[3] = cmp(-0.0F, 0.0F) == 0;
    const auto unordered = cmp(__builtin_nanf(""), 1.0F);
    out[4] = (unordered < 0) || (unordered == 0) || (0 < unordered);
    out[5] = cmp(rank{5}, rank{1}) == s::weak_ordering::greater;
}
```

以下独立反例使用 C++17 编译；该语言模式未声明 compare_three_way。

```cpp
#include <asc/std/compare>

namespace s = asc::std;

extern "C" __global__ __vector__ void rejected_example_compare_compare_three_way(__gm__ int* out)
{
    out[0] = s::compare_three_way{}(1, 2) < 0;
}
```

## 关联API

- [本头文件的接口列表](asc_std_compare.md)
