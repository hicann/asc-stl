# asc::std::destroy_n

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

头文件路径为：`<asc/std/memory>`。

`asc::std::destroy_n`结束从起始位置起指定数量对象的生命周期。

标准语义参考：[cppreference `memory`](https://en.cppreference.com/w/cpp/header/memory)。

## 函数原型

```cpp
namespace asc::std {
template<class ForwardIterator, class Size> constexpr ForwardIterator destroy_n(ForwardIterator first, Size count);
} // namespace asc::std
```

## 参数说明

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `ForwardIterator` | 遍历输入范围所使用的迭代器类型；须满足原型要求的遍历能力。 |
| `Size` | 表示元素数量、维度、位宽或索引的类型或编译期值，具体由声明确定。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `first` | 输入 | 输入范围的起始迭代器或指针。 |
| `count` | 输入 | 参与操作的元素数量。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `ForwardIterator` | 返回已销毁对象范围之后的位置。 |

## 约束说明

- 存储由调用方提供并满足对齐要求。
- 当回滚会引发异常时，Device侧相关操作必须不抛出异常。

## 调用示例

### SIMD 编程：销毁暂存记录并提交分块长度

两个记录都活跃时累计值仍为零。调用析构函数后，两项长度都被提交。由此得到该行需要从输入发布到输出的有效元素数。

每个矢量核处理一行。输入和输出行均占 8 个 int（32 字节），首地址按 32 字节对齐且缓冲区独立。lengths 中每行两个非负长度，和不超过 8。例如 [5,3] 搬运完整的 32 字节，[1,2] 只搬运前 12 字节，[0,0] 跳过该行。输出行中其余元素保留调用前的值。

```cpp
#include <asc/std/memory>
#include "c_api/asc_simd.h"

namespace destroy_n_record_simd_detail {
struct Commit {
    int length;
    int* total;
    __aicore__ Commit(int value, int* result) : length(value), total(result) {}
    __aicore__ ~Commit() { *total += length; }
};

__aicore__ int valid_length(int a, int b)
{
    int total = 0;
    alignas(Commit) unsigned char bytes[2 * sizeof(Commit)];
    auto* records = reinterpret_cast<Commit*>(bytes);
    asc::std::construct_at(records, a, &total);
    asc::std::construct_at(records + 1, b, &total);
    auto* end = asc::std::destroy_n(records, 2);
    if (end != records + 2) { return -1; }
    return total;
}
}

__global__ __vector__ void destroy_n_record_simd(
    __gm__ int* input, __gm__ const int* lengths, __gm__ int* output, unsigned rows)
{
    asc_init();
    const unsigned row = block_idx;
    if (row >= rows) { return; }
    const int count = destroy_n_record_simd_detail::valid_length(lengths[2 * row], lengths[2 * row + 1]);
    if (count <= 0 || count > 8) { return; }

    __ubuf__ int values[8];
    const unsigned bytes = static_cast<unsigned>(count) * sizeof(int);
    asc_copy_gm2ub_align(values, input + 8 * row, bytes);
    asc_sync_notify(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm_align(output + 8 * row, values, bytes);
    asc_sync();
}
```

### SIMT 编程：销毁暂存记录并提交分块长度

两个记录都活跃时累计值仍为零。调用析构函数后，两项长度都被提交。每个线程写出自身分块的有效长度。输入 [4,3,5,1] 输出 [7,6]。

网格至少覆盖 tiles 个线程，每个线程独立管理自身局部存储。 每块输入为相邻的两个非负长度，输出与输入分开存放。

```cpp
#include <asc/std/memory>
#include "simt_api/asc_simt.h"

namespace destroy_n_record_simt_detail {
struct Commit {
    int length;
    int* total;
    CANN_ASC_STL_SIMT_API Commit(int value, int* result) : length(value), total(result) {}
    CANN_ASC_STL_SIMT_API ~Commit() { *total += length; }
};

CANN_ASC_STL_SIMT_API int valid_length(int a, int b)
{
    int total = 0;
    alignas(Commit) unsigned char bytes[2 * sizeof(Commit)];
    auto* records = reinterpret_cast<Commit*>(bytes);
    asc::std::construct_at(records, a, &total);
    asc::std::construct_at(records + 1, b, &total);
    auto* end = asc::std::destroy_n(records, 2);
    if (end != records + 2) { return -1; }
    return total;
}
}

__global__ void destroy_n_record_simt(const int* input, int* output, unsigned tiles)
{
    const unsigned tile = blockIdx.x * blockDim.x + threadIdx.x;
    if (tile < tiles) {
        output[tile] = destroy_n_record_simt_detail::valid_length(input[2 * tile], input[2 * tile + 1]);
    }
}
```

## 关联API

- [本头文件的接口列表](asc_std_memory.md)
