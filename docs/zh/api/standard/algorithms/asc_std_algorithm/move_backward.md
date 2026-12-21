# asc::std::move_backward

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

头文件路径为：`<asc/std/algorithm>`。

`asc::std::move_backward`从尾部向前移动范围中的元素；在调用者所在执行主体内顺序执行。

标准语义参考：[cppreference `algorithm`](https://en.cppreference.com/w/cpp/header/algorithm)。

## 函数原型

```cpp
namespace asc::std {
template <class BidirectionalIterator1, class BidirectionalIterator2>
constexpr BidirectionalIterator2 move_backward(
    BidirectionalIterator1 first, BidirectionalIterator1 last, BidirectionalIterator2 result);
}  // namespace asc::std
```

## 参数说明

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `BidirectionalIterator1` | 遍历输入范围所使用的迭代器类型；须满足原型要求的遍历能力。 |
| `BidirectionalIterator2` | 遍历输入范围所使用的迭代器类型；须满足原型要求的遍历能力。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `first` | 输入 | 输入范围的起始迭代器或指针。 |
| `last` | 输入 | 输入范围的结束位置，不包含该位置。 |
| `result` | 输出 | 输出范围的末端（排他）；向其之前依次写入输入元素，前方须有足够容量。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `BidirectionalIterator2` | 返回输出范围中已写入部分的起始位置。 |

## 约束说明

- 返回与输出参数同类型的迭代器，保留计数等适配器状态。连续指针优化路径开启库断言时检查输入距离非负。调用方须保证输出容量足够。
- 提供顺序执行且不进行动态内存分配的重载。

## 调用示例

### SIMT · 在局部缓冲区中后移载荷

从后向前移动前三个元素，为帧头留出一位并填入标记 1。一维网格每线程处理一行。输入行 `[9, 2, 6, 1], [0, 3, 0, 4]` 的结果为 `[1, 9, 2, 6], [1, 0, 3, 0]`。

```cpp
#include <asc/std/algorithm>
#include <asc/std/cstddef>

__global__ void stage_move_backward(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int* row = input + 4 * i;
    int values[4];
    asc::std::copy_n(row, 4, values);
    asc::std::move_backward(values, values + 3, values + 4);
    values[0] = 1;
    asc::std::copy_n(values, 4, output + 4 * i);
}
```

## 关联API

- [本头文件的接口列表](asc_std_algorithm.md)
