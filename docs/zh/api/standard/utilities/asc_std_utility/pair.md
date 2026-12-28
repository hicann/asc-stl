# asc::std::pair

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

`asc::std::pair`按位置保存两个不同类型的元素。

标准语义参考：[cppreference `utility`](https://en.cppreference.com/w/cpp/header/utility)。

## 声明

### 原型1

```cpp
namespace asc::std {
template<class T1, class T2> struct pair;
} // namespace asc::std
```

### 原型2

```cpp
namespace asc::std {
template<class, class> class pair;
} // namespace asc::std
```

## 约束说明

- 异常规格以对应声明为准；Device侧使用的元素操作须不抛出异常。
- `asc::std::pair` 直接支持 `==`、`!=`、`<`、`>`、`<=` 和 `>=`，无需引入 `rel_ops`。
- 在支持三向比较和概念的 C++20 环境中，还可使用 `<=>`。首成员无序时，直接返回无序，第二个成员不参与比较。

## 调用示例

### SIMT · 保存半开区间的两个端点

输入起止位置满足起点不大于终点，输出区间长度。 一维网格每线程处理一条。输入 `[[2,5],[8,8]]` 得到 `[[3],[0]]`。

```cpp
#include <asc/std/utility>
#include <asc/std/cstddef>

__global__ void tile_utility_pair(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int* row = input + 2 * i;
    const asc::std::pair<int, int> extent{row[0], row[1]};
    output[i] = extent.second - extent.first;
}
```

## 关联API

- [`asc::std::operator<=>`（pair，C++20）](pair_operator_three_way.md)
- [本头文件的接口列表](asc_std_utility.md)
