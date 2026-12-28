# `asc::std::operator<=>`（pair）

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

头文件路径为：`<asc/std/utility>`。

从 C++20 起，按字典序对同类型的两个 `pair` 进行三向比较。先比较两个 `first` 成员。结果为小于、大于或无序时，立即返回该结果。只有两个 `first` 等价时，才比较 `second`。

## 函数原型

以下为 `asc::std` 命名空间中的简化声明。

```cpp
template<class T1, class T2>
constexpr auto operator<=>(const pair<T1, T2>& left, const pair<T1, T2>& right);
```

## 参数说明

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `left` | 输入 | 比较的左操作数，比较不修改它。 |
| `right` | 输入 | 比较的右操作数，比较不修改它。 |

`T1`、`T2`是pair的第一、第二元素类型。

## 返回值说明

返回两个成员比较类别中较弱的一种。只要有一个成员产生偏序，结果就是 `partial_ordering`。否则，若有一个成员产生弱序，结果为 `weak_ordering`。两个成员都产生强序时，结果为 `strong_ordering`。

具备标准比较库的 Host 返回 `std` 命名空间中的类别。Device 和不具备标准比较库的 Host 使用 `asc::std` 中的类别。若结果无序，与零进行 `<`、`>`、`<=`、`>=` 比较均返回 `false`。

## 约束说明

- 需要支持三向比较和概念的 C++20 编译环境。每种成员类型的 `<` 表达式须可用于布尔判断。
- 满足三向比较要求的成员保留其比较类别。仅提供严格弱序 `<` 的类型可通过双向小于比较合成弱序，无需提供 `==`。
- 两个成员的比较均不抛出异常时，`operator<=>` 为 `noexcept`。
- 在 Device 上，成员比较须能在当前执行位置调用，且不得抛出异常。

## 调用示例

### SIMT · 比较候选分数和索引

按一维网格启动至少 `count` 个线程，每个线程比较相邻两个候选。输入缓冲区包含 `2 * count` 个候选，输出缓冲区独立，包含 `count` 个整数。

每个候选由分数和索引组成。先比较分数，分数等价时再比较索引。若任一分数为 NaN，索引不参与比较。用 `-1`、`0`、`1`、`2` 分别表示小于、等价、大于和无序。输入 `[(2,9),(3,1)]`、`[(2,1),(2,1)]`、`[(4,8),(4,3)]`、`[(NaN,0),(1,1)]`，输出为 `[-1,0,1,2]`。

```cpp
#include <asc/std/utility>
#include <asc/std/cstddef>

struct Candidate {
    float score;
    unsigned index;
};

__global__ void compare_candidates(const Candidate* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    using key = asc::std::pair<float, unsigned>;
    const Candidate a = input[2 * i];
    const Candidate b = input[2 * i + 1];
    const auto order = key{a.score, a.index} <=> key{b.score, b.index};
    if (order < 0) {
        output[i] = -1;
    } else if (order > 0) {
        output[i] = 1;
    } else {
        output[i] = order == 0 ? 0 : 2;
    }
}
```

## 关联API

- [本头文件的接口列表](asc_std_utility.md)
