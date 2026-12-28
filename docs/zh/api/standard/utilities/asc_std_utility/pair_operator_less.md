# `asc::std::operator<`（pair）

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

按字典序判断 `left` 是否小于 `right`。只有 `first` 比较等价时，才继续比较 `second`。

## 函数原型

以下为 `asc::std` 命名空间中的简化声明。

```cpp
template<class T1, class T2>
constexpr bool operator<(const pair<T1, T2>& left, const pair<T1, T2>& right)
#if __cplusplus >= 202002L && __cpp_impl_three_way_comparison >= 201907L && __cpp_concepts >= 201907L
    noexcept(noexcept(left <=> right));
#else
    noexcept(noexcept(left.first < right.first && left.second < right.second));
#endif
```

## 参数说明

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `left` | 输入 | 比较的左操作数，比较不修改它。 |
| `right` | 输入 | 比较的右操作数，比较不修改它。 |

`T1`、`T2`是pair的第一、第二元素类型。

## 返回值说明

返回`bool`，比较关系成立时为`true`，否则为`false`。

## 约束说明

- C++17 使用成员的 `<` 运算，要求它定义严格弱序。
- C++20 启用三向比较和概念时，成员的 `<` 表达式须可用于布尔判断。此时依据 `(left <=> right) < 0` 判断。若比较结果无序，返回 `false`。首成员无序时不比较次成员。

## 调用示例

### SIMT · 对稀疏坐标进行字典序比较

行号优先，同一行按列号比较。 一维网格每线程处理一条。输入 `[[1,8,2,0],[2,1,2,0]]` 得到 `[[1],[0]]`。

```cpp
#include <asc/std/utility>
#include <asc/std/cstddef>

__global__ void tile_utility_pair_operator_less(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int* row = input + 4 * i;
    const auto lhs = asc::std::make_pair(row[0], row[1]);
    const auto rhs = asc::std::make_pair(row[2], row[3]);
    output[i] = lhs < rhs;
}
```

## 关联API

- [`asc::std::operator<=>`（pair，C++20）](pair_operator_three_way.md)
- [本头文件的接口列表](asc_std_utility.md)
