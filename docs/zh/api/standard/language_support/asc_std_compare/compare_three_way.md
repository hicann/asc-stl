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

### SIMT 编程：选择峰值并打破索引并列

每条记录有两个候选峰，每个候选由浮点响应值和无符号输入索引组成。一个线程先比较两个响应，取响应较大者的索引。持平时再用同一个比较器比较整数索引，取较小者，使并列结果稳定。任一响应为 NaN 时返回 `0xffffffffu`，该值保留为无有效索引的标记。输入候选对 `[(3,9),(1,2)]`、`[(-0,7),(+0,3)]`、`[(NaN,1),(2,8)]`，输出 `[9,3,0xffffffff]`。

按一维网格启动至少 `count` 个线程。输入、输出使用独立缓冲区，超出任务数的线程直接返回。

```cpp
#include <asc/std/compare>
#include <asc/std/cstddef>

struct PeakCandidate {
    float score;
    unsigned index;
};

__global__ void select_peak_index(const PeakCandidate* peaks, unsigned* indices, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const PeakCandidate left = peaks[2 * i];
    const PeakCandidate right = peaks[2 * i + 1];
    const asc::std::compare_three_way compare{};
    const auto order = compare(left.score, right.score);
    if (order == asc::std::partial_ordering::unordered) {
        indices[i] = 0xffffffffu;
    } else if (order == 0) {
        indices[i] = compare(left.index, right.index) < 0 ? left.index : right.index;
    } else {
        indices[i] = order > 0 ? left.index : right.index;
    }
}
```

独立反例使用 C++17 编译。该语言模式仅可包含头文件，未声明 `asc::std::compare_three_way`。

```cpp
#include <asc/std/compare>

extern "C" __global__ __vector__ void rejected_example_compare_compare_three_way(__gm__ int* out)
{
    out[0] = asc::std::compare_three_way{}(1, 2) < 0;
}
```

## 关联API

- [本头文件的接口列表](asc_std_compare.md)
