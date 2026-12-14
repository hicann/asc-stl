# asc::std::uninitialized_construct_using_allocator

## 产品支持情况

<!-- npu="950" id1 -->
- Ascend 950PR&950DT系列产品：本页为兼容性说明，所述接口未提供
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

本页保留原入口用于兼容性说明。`<asc/std/memory>`当前未提供`asc::std::uninitialized_construct_using_allocator`。

普通对象可用[`construct_at`](construct_at.md)构造，并用[`destroy_at`](destroy_at.md)销毁；这不会自动注入分配器。需要分配器构造的类型须由调用方显式传入其构造函数要求的参数。

## 函数原型

当前产品不声明本页标题所示的接口。请使用下述已提供的接口。

## 参数说明

本页不声明可调用的接口参数。

## 返回值说明

本页不声明接口返回值；替代调用的结果见调用示例。

## 约束说明

- `<asc/std/memory>`当前未提供`asc::std::uninitialized_construct_using_allocator`。
- 普通对象可用[`construct_at`](construct_at.md)构造，并用[`destroy_at`](destroy_at.md)销毁；这不会自动注入分配器。需要分配器构造的类型须由调用方显式传入其构造函数要求的参数。

## 调用示例

### SIMD 编程：以资源偏移构造分块位置

本条目记录兼容性边界。此版本由调用方明确传入标签、资源和局部元素数来构造对象。由此得到该行需要从输入发布到输出的有效元素数。

每个矢量核处理一行。输入和输出行均占 8 个 int（32 字节），首地址按 32 字节对齐且缓冲区独立。lengths 中每行两个非负长度，和不超过 8。例如 [5,3] 搬运完整的 32 字节，[1,2] 只搬运前 12 字节，[0,0] 跳过该行。输出行中其余元素保留调用前的值。

```cpp
#include <asc/std/memory>
#include "c_api/asc_simd.h"

namespace uninitialized_construct_using_allocator_record_simd_detail {
struct Resource { int offset; };
struct Count {
    using allocator_type = Resource;
    int value;
    __aicore__ Count(asc::std::allocator_arg_t, const Resource& resource, int local)
        : value(resource.offset + local) {}
};

__aicore__ int valid_length(int a, int b)
{
    const Resource region{a};
    alignas(Count) unsigned char bytes[sizeof(Count)];
    auto* tile = asc::std::construct_at(reinterpret_cast<Count*>(bytes), asc::std::allocator_arg, region, b);
    const int count = tile->value;
    asc::std::destroy_at(tile);
    return count;
}
}

__global__ __vector__ void uninitialized_construct_using_allocator_record_simd(
    __gm__ int* input, __gm__ const int* lengths, __gm__ int* output, unsigned rows)
{
    asc_init();
    const unsigned row = block_idx;
    if (row >= rows) { return; }
    const int count = uninitialized_construct_using_allocator_record_simd_detail::valid_length(lengths[2 * row], lengths[2 * row + 1]);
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

### SIMT 编程：以资源偏移构造分块位置

本条目记录兼容性边界。此版本由调用方明确传入标签、资源和局部元素数来构造对象。每个线程写出自身分块的有效长度。输入 [4,3,5,1] 输出 [7,6]。

网格至少覆盖 tiles 个线程，每个线程独立管理自身局部存储。 每块输入为相邻的两个非负长度，输出与输入分开存放。

```cpp
#include <asc/std/memory>
#include "simt_api/asc_simt.h"

namespace uninitialized_construct_using_allocator_record_simt_detail {
struct Resource { int offset; };
struct Count {
    using allocator_type = Resource;
    int value;
    CANN_ASC_STL_SIMT_API Count(asc::std::allocator_arg_t, const Resource& resource, int local)
        : value(resource.offset + local) {}
};

CANN_ASC_STL_SIMT_API int valid_length(int a, int b)
{
    const Resource region{a};
    alignas(Count) unsigned char bytes[sizeof(Count)];
    auto* tile = asc::std::construct_at(reinterpret_cast<Count*>(bytes), asc::std::allocator_arg, region, b);
    const int count = tile->value;
    asc::std::destroy_at(tile);
    return count;
}
}

__global__ void uninitialized_construct_using_allocator_record_simt(const int* input, int* output, unsigned tiles)
{
    const unsigned tile = blockIdx.x * blockDim.x + threadIdx.x;
    if (tile < tiles) {
        output[tile] = uninitialized_construct_using_allocator_record_simt_detail::valid_length(input[2 * tile], input[2 * tile + 1]);
    }
}
```

## 关联API

- [本头文件的接口列表](asc_std_memory.md)
