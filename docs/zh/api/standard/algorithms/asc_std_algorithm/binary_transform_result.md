# asc::std::ranges::binary_transform_result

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

头文件为 `<asc/std/algorithm>`。保存范围算法返回的输入和输出位置，不拥有底层存储。

## 声明

该名称是对应结果类的别名。

```cpp
namespace asc::std::ranges {
template <class Iterator1, class Iterator2, class Output>
using binary_transform_result = in_in_out_result<Iterator1, Iterator2, Output>;
}  // namespace asc::std::ranges
```

## 参数说明

| 字段 | 含义 |
| --- | --- |
| `in1` | 输入位置。 |
| `in2` | 输入位置。 |
| `out` | 输出位置。 |

## 约束说明

满足各字段转换条件时，可从左值复制或从右值移动转换为相应结果类型。字段中的指针和迭代器不延长被引用存储的生命周期；非借用临时范围的输入位置为 `dangling`。

## 调用示例

### SIMT · 记录两路残差相加后的写入量

将两路双通道残差相加，在第三槽用结果结构的输出位置记录数量。一维网格每线程处理一行。输入行 `[4, 0, 2, 4], [1, 3, 2, 1]` 的结果为 `[6, 4, 2], [3, 4, 2]`。

```cpp
#include <asc/std/algorithm>
#include <asc/std/cstddef>

__global__ void consume_binary_transform_result(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int* row = input + 4 * i;
    int values[4] = {row[0], row[1], row[2], row[3]};
    int left[2] = {values[0], values[1]}, right[2] = {values[2], values[3]};
    int* dest = output + 3 * i;
    const asc::std::ranges::binary_transform_result<int*, int*, int*> merged =
        asc::std::ranges::transform(left, right, dest, [](int a, int b) { return a + b; });
    dest[2] = static_cast<int>(merged.out - dest);
}
```

## 关联API

- [<asc/std/algorithm>](asc_std_algorithm.md)
