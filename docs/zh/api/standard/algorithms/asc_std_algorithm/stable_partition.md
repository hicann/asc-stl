# asc::std::stable_partition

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

`asc::std::stable_partition`按谓词分区并保持各组内部原有顺序；在调用者所在执行主体内顺序执行。

该接口的可用位置为Host；Host、AI Core SIMD编程。

标准语义参考：[cppreference `algorithm`](https://en.cppreference.com/w/cpp/header/algorithm)。

## 函数原型

### 原型1

```cpp
namespace asc::std {
template <class ForwardIterator, class Predicate>
constexpr ForwardIterator stable_partition(ForwardIterator first, ForwardIterator last, Predicate predicate);
}  // namespace asc::std
```

该原型适用于`C++17+`，可用位置为Host、AI Core SIMD编程。

## 参数说明

### 原型1的参数

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `ForwardIterator` | 遍历输入范围所使用的迭代器类型；须满足原型要求的遍历能力。 |
| `Predicate` | 判断元素是否满足条件的可调用对象类型。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `first` | 输入 | 输入范围的起始迭代器或指针。 |
| `last` | 输入 | 输入范围的结束位置，不包含该位置。 |
| `predicate` | 输入 | 用于判断元素是否满足条件的可调用对象。 |

## 返回值说明

| 适用原型 | 返回值类型 | 含义 |
| --- | --- | --- |
| 原型1 | `ForwardIterator` | 返回稳定分区后两组元素的分界位置。 |

## 约束说明

- 使用C++17。
- stable_sort/stable_partition/inplace_merge的非分配、非递归random-access pointer核心。
- Host+普通AICore。

## 调用示例

### SIMD · 按有效性稳定分组标签

正值移到零值前，保留两组各自原有的顺序。每个向量核在控制段处理一条记录，以一次 DMA 写出八字结果，前 4 个整数为有效载荷，剩余补零。输出首地址按 32 字节对齐，启动 `count` 个核。首个示例输入 `[4,0,3,0]` 写出 `[4,3,0,0,0,0,0,0]`。

```cpp
#include <asc/std/algorithm>
#include <asc/std/cstddef>
#include "c_api/asc_simd.h"

__global__ __vector__ void emit_stable_partition(__gm__ int* input, __gm__ int* output, unsigned count)
{
    asc_init();
    const auto tile = static_cast<asc::std::size_t>(block_idx);
    if (tile >= count) {
        return;
    }
    int values[4];
    for (unsigned j = 0; j < 4; ++j) {
        values[j] = input[4 * tile + j];
    }
    asc::std::stable_partition(values, values + 4, [](int x) { return x > 0; });
    __ubuf__ int record[8];
    for (unsigned j = 0; j < 8; ++j) {
        record[j] = j < 4 ? values[j] : 0;
    }
    asc_sync_notify(PIPE_S, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_S, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 8 * tile, record, sizeof(record));
    asc_sync();
}
```

## 关联API

- [`asc::parallel::stable_partition`](../../../extension/device_parallel_algorithms_and_arguments/asc_algorithm/parallel_stable_partition.md)：使用执行策略提交异步设备操作。
