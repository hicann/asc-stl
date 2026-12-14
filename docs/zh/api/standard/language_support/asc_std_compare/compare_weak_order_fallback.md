# asc::std::compare_weak_order_fallback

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

`asc::std::compare_weak_order_fallback`是比较函数对象类型；构造对象后可调用，优先使用可用的三路比较，否则根据`==`和`<`合成`asc::std::weak_ordering`。

标准语义参考：[cppreference `compare`](https://en.cppreference.com/w/cpp/header/compare)。

## 声明

以默认构造的函数对象比较两个值，例如 `compare_weak_order_fallback{}(left, right)`。

```cpp
namespace asc::std {
struct compare_weak_order_fallback {
    template <class T, class U>
    [[nodiscard]] constexpr weak_ordering operator()(T&& left, U&& right) const;
};
} // namespace asc::std
```

## 参数说明

两个参数都是转发引用。`T` 和 `U` 分别由第一个操作数 `left` 和第二个操作数 `right` 推导，可以不同。比较方向是 `left` 相对于 `right`。

## 返回值说明

返回 `weak_ordering`。结果可与该类型的 `less`、`equivalent`、`greater` 比较。

## 约束说明

在 C++17 中，比较器使用元素的普通比较运算符。在 C++20 中先检查两种实参类型是否可做三路比较，如果可以，就把三路比较结果映射为此接口指定的类别。普通比较路径先判断两者相等，再判断 left < right。两项均为假时返回 greater。因此输入须满足这一排序约定；输入可能无序时可使用 compare_partial_order_fallback。

## 调用示例

### SIMT 编程：优先级等价时保留左项

每条记录输入两个无符号任务码，高位表示优先级，低两位是任务标识。比较只看优先级，较小优先级排在前面，等价时保留左项。C++17 调用普通关系运算，C++20 的自定义三路比较返回弱序。输入 `[(9,11), (12,5), (4,8)]`，输出来源编号 `[0,1,0]`。

按一维网格启动至少 `count` 个线程。输入、输出使用独立缓冲区，超出任务数的线程直接返回。

```cpp
#include <asc/std/compare>
#include <asc/std/cstddef>

struct PriorityCode {
    unsigned code;

    friend __aicore__ bool operator==(PriorityCode a, PriorityCode b)
    {
        return (a.code >> 2) == (b.code >> 2);
    }

    friend __aicore__ bool operator<(PriorityCode a, PriorityCode b)
    {
        return (a.code >> 2) < (b.code >> 2);
    }

#if __cplusplus >= 202002L
    friend __aicore__ asc::std::weak_ordering operator<=>(PriorityCode a, PriorityCode b)
    {
        if (a < b) {
            return asc::std::weak_ordering::less;
        }
        return b < a ? asc::std::weak_ordering::greater : asc::std::weak_ordering::equivalent;
    }
#endif
};

__global__ void pick_priority_sources(const unsigned* tasks, unsigned char* selected, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const PriorityCode left{tasks[2 * i]};
    const PriorityCode right{tasks[2 * i + 1]};
    const auto order = asc::std::compare_weak_order_fallback{}(left, right);
    selected[i] = asc::std::is_gt(order) ? 1 : 0;
}
```

## 关联API

- [本头文件的接口列表](asc_std_compare.md)
