# asc::std::stable_sort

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

`asc::std::stable_sort`排序范围并保持等价元素的原有相对顺序；在调用者所在执行主体内顺序执行。

该接口的可用位置为Host、AI Core SIMD编程。

标准语义参考：[cppreference `algorithm`](https://en.cppreference.com/w/cpp/header/algorithm)。

## 函数原型

### 原型1

```cpp
namespace asc::std {
template <class RandomAccessIterator, class Compare>
constexpr void stable_sort(RandomAccessIterator first, RandomAccessIterator last, Compare compare);
}  // namespace asc::std
```

### 原型2

```cpp
namespace asc::std {
template <class RandomAccessIterator>
constexpr void stable_sort(RandomAccessIterator first, RandomAccessIterator last);
}  // namespace asc::std
```

## 参数说明

### 原型1的参数

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `RandomAccessIterator` | 遍历输入范围所使用的迭代器类型；须满足原型要求的遍历能力。 |
| `Compare` | 定义元素先后顺序的比较对象类型。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `first` | 输入 | 输入范围的起始迭代器或指针。 |
| `last` | 输入 | 输入范围的结束位置，不包含该位置。 |
| `compare` | 输入 | 用于确定元素顺序的比较对象。 |

### 原型2的参数

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `RandomAccessIterator` | 遍历输入范围所使用的迭代器类型；须满足原型要求的遍历能力。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `first` | 输入 | 输入范围的起始迭代器或指针。 |
| `last` | 输入 | 输入范围的结束位置，不包含该位置。 |

## 返回值说明

无返回值。

## 约束说明

- 两个端点须属于同一序列。开启库断言时检查 `last - first >= 0`，允许空区间。
- stable_sort/stable_partition/inplace_merge的非分配、非递归random-access pointer核心。
- Host+普通AICore。

## 调用示例

### SIMD · 按优先级稳定排序任务

用输入下标作为通道号。优先级相等时保持输入顺序，输出排序后的通道号。每个向量核在控制段处理一条记录，以一次 DMA 写出八字结果，前 4 个整数为有效载荷，剩余补零。输出首地址按 32 字节对齐，启动 `count` 个核。首个示例输入 `[2,1,2,1]` 写出 `[1,3,0,2,0,0,0,0]`。

```cpp
#include <asc/std/algorithm>
#include <asc/std/cstddef>
#include "c_api/asc_simd.h"

__global__ __vector__ void emit_stable_sort(__gm__ int* input, __gm__ int* output, unsigned count)
{
    asc_init();
    const auto tile = static_cast<asc::std::size_t>(block_idx);
    if (tile >= count) {
        return;
    }
    struct Job { int priority; int channel; };
    Job jobs[4];
    for (int j = 0; j < 4; ++j) {
        jobs[j] = {input[4 * tile + j], j};
    }
    asc::std::stable_sort(jobs, jobs + 4, [](const Job& a, const Job& b) { return a.priority < b.priority; });
    __ubuf__ int record[8];
    for (unsigned j = 0; j < 8; ++j) {
        record[j] = j < 4 ? jobs[j].channel : 0;
    }
    asc_sync_notify(PIPE_S, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_S, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 8 * tile, record, sizeof(record));
    asc_sync();
}
```

## 关联API

- [本头文件的接口列表](asc_std_algorithm.md)
