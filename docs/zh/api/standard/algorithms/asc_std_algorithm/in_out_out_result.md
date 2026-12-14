# asc::std::ranges::in_out_out_result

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

下面的类声明节选仅展示结果字段，省略字段属性及转换运算。

```cpp
namespace asc::std::ranges {
template <class Input, class Output1, class Output2>
struct in_out_out_result {
    Input in;
    Output1 out1;
    Output2 out2;
};
}  // namespace asc::std::ranges
```

## 参数说明

| 字段 | 含义 |
| --- | --- |
| `in` | 输入位置。 |
| `out1` | 输出位置。 |
| `out2` | 输出位置。 |

## 约束说明

满足各字段转换条件时，可从左值复制或从右值移动转换为相应结果类型。字段中的指针和迭代器不延长被引用存储的生命周期；非借用临时范围的输入位置为 `dangling`。

## 调用示例

### SIMT · 从分区结果计算两类任务数量

正工作量和等待项写入两个互不重叠的 GM 输出段，每段四槽。未占用槽填 -1，最后两项由返回的结束位置计算各段实际数量。一维网格每线程处理一行。输入行 `[4, 0, 2, 4], [1, 3, 2, 1]` 的结果为 `[4, 2, 4, -1, 0, -1, -1, -1, 3, 1], [1, 3, 2, 1, -1, -1, -1, -1, 4, 0]`。

```cpp
#include <asc/std/algorithm>
#include <asc/std/cstddef>

__global__ void consume_in_out_out_result(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int* row = input + 4 * i;
    int* yes = output + 10 * i;
    int* no = yes + 4;
    asc::std::fill_n(yes, 8, -1);
    const asc::std::ranges::in_out_out_result<const int*, int*, int*> ends =
        asc::std::ranges::partition_copy(row, row + 4, yes, no, [](int x) { return x > 0; });
    yes[8] = static_cast<int>(ends.out1 - yes);
    yes[9] = static_cast<int>(ends.out2 - no);
}
```

## 关联API

- [<asc/std/algorithm>](asc_std_algorithm.md)
