# asc::std::allocator_traits::allocate_at_least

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

本页保留原入口用于兼容性说明。`allocator_traits`没有`allocate_at_least`静态成员；本页不承诺标准库同名成员的可用性。

已提供的自由函数为[`asc::std::allocate_at_least`](allocate_at_least.md)，调用形式是`asc::std::allocate_at_least(allocator, count)`。

## 函数原型

当前产品不声明本页标题所示的接口。请使用下述已提供的接口。

## 参数说明

本页不声明可调用的接口参数。

## 返回值说明

本页不声明接口返回值；替代调用的结果见调用示例。

## 约束说明

- `allocator_traits`没有`allocate_at_least`静态成员；本页不承诺标准库同名成员的可用性。
- 已提供的自由函数为[`asc::std::allocate_at_least`](allocate_at_least.md)，调用形式是`asc::std::allocate_at_least(allocator, count)`。

## 调用示例

### SIMD 编程：接收实际分配容量

该兼容性条目使用公开自由函数 asc::std::allocate_at_least。普通分配器的请求数为 1，回退路径返回同一数量；带成员 allocate_at_least 的分配器将请求扩展到两个元素。用返回的 ptr/count 构造两个值并归还实际容量。由此得到该行需要从输入发布到输出的有效元素数。

每个矢量核处理一行。输入和输出行均占 8 个 int（32 字节），首地址按 32 字节对齐且缓冲区独立。lengths 中每行两个非负长度，和不超过 8。例如 [5,3] 搬运完整的 32 字节，[1,2] 只搬运前 12 字节，[0,0] 跳过该行。输出行中其余元素保留调用前的值。

```cpp
#include <asc/std/memory>
#include "c_api/asc_simd.h"

namespace allocator_traits_allocate_at_least_record_simd_detail {
template<class T>
struct Pool {
    using value_type = T;
    T* slots;
    unsigned* reserved;
    __aicore__ T* allocate(asc::std::size_t n)
    {
        if (*reserved || n == 0 || n > 2) { return nullptr; }
        *reserved = static_cast<unsigned>(n);
        return slots;
    }
    __aicore__ void deallocate(T* p, asc::std::size_t n) noexcept
    {
        if (p == slots && *reserved == n) { *reserved = 0; }
    }
    __aicore__ asc::std::size_t max_size() const noexcept { return 2; }
};

struct Rounded : Pool<int> {
    __aicore__ asc::std::allocation_result<int*> allocate_at_least(asc::std::size_t n)
    {
        if (n > 2) { return {nullptr, 0}; }
        return {allocate(2), 2};
    }
};

__aicore__ int valid_length(int a, int b)
{
    int words[2]{};
    unsigned reserved = 0;
    Pool<int> exact{words, &reserved};
    auto one = asc::std::allocate_at_least(exact, 1);
    if (one.ptr != words || one.count != 1) { return -1; }
    exact.deallocate(one.ptr, one.count);
    Rounded rounded{{words, &reserved}};
    auto batch = asc::std::allocate_at_least(rounded, 1);
    if (!batch.ptr || batch.count < 2) { return -1; }
    asc::std::construct_at(batch.ptr, a);
    asc::std::construct_at(batch.ptr + 1, b);
    const int result = batch.ptr[0] + batch.ptr[1];
    asc::std::destroy_n(batch.ptr, 2);
    rounded.deallocate(batch.ptr, batch.count);
    return reserved == 0 ? result : -1;
}
}

__global__ __vector__ void allocator_traits_allocate_at_least_record_simd(
    __gm__ int* input, __gm__ const int* lengths, __gm__ int* output, unsigned rows)
{
    asc_init();
    const unsigned row = block_idx;
    if (row >= rows) { return; }
    const int count = allocator_traits_allocate_at_least_record_simd_detail::valid_length(lengths[2 * row], lengths[2 * row + 1]);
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

### SIMT 编程：接收实际分配容量

该兼容性条目使用公开自由函数 asc::std::allocate_at_least。普通分配器的请求数为 1，回退路径返回同一数量；带成员 allocate_at_least 的分配器将请求扩展到两个元素。用返回的 ptr/count 构造两个值并归还实际容量。每个线程写出自身分块的有效长度。输入 [4,3,5,1] 输出 [7,6]。

网格至少覆盖 tiles 个线程，每个线程独立管理自身局部存储。 每块输入为相邻的两个非负长度，输出与输入分开存放。

```cpp
#include <asc/std/memory>
#include "simt_api/asc_simt.h"

namespace allocator_traits_allocate_at_least_record_simt_detail {
template<class T>
struct Pool {
    using value_type = T;
    T* slots;
    unsigned* reserved;
    CANN_ASC_STL_SIMT_API T* allocate(asc::std::size_t n)
    {
        if (*reserved || n == 0 || n > 2) { return nullptr; }
        *reserved = static_cast<unsigned>(n);
        return slots;
    }
    CANN_ASC_STL_SIMT_API void deallocate(T* p, asc::std::size_t n) noexcept
    {
        if (p == slots && *reserved == n) { *reserved = 0; }
    }
    CANN_ASC_STL_SIMT_API asc::std::size_t max_size() const noexcept { return 2; }
};

struct Rounded : Pool<int> {
    CANN_ASC_STL_SIMT_API asc::std::allocation_result<int*> allocate_at_least(asc::std::size_t n)
    {
        if (n > 2) { return {nullptr, 0}; }
        return {allocate(2), 2};
    }
};

CANN_ASC_STL_SIMT_API int valid_length(int a, int b)
{
    int words[2]{};
    unsigned reserved = 0;
    Pool<int> exact{words, &reserved};
    auto one = asc::std::allocate_at_least(exact, 1);
    if (one.ptr != words || one.count != 1) { return -1; }
    exact.deallocate(one.ptr, one.count);
    Rounded rounded{{words, &reserved}};
    auto batch = asc::std::allocate_at_least(rounded, 1);
    if (!batch.ptr || batch.count < 2) { return -1; }
    asc::std::construct_at(batch.ptr, a);
    asc::std::construct_at(batch.ptr + 1, b);
    const int result = batch.ptr[0] + batch.ptr[1];
    asc::std::destroy_n(batch.ptr, 2);
    rounded.deallocate(batch.ptr, batch.count);
    return reserved == 0 ? result : -1;
}
}

__global__ void allocator_traits_allocate_at_least_record_simt(const int* input, int* output, unsigned tiles)
{
    const unsigned tile = blockIdx.x * blockDim.x + threadIdx.x;
    if (tile < tiles) {
        output[tile] = allocator_traits_allocate_at_least_record_simt_detail::valid_length(input[2 * tile], input[2 * tile + 1]);
    }
}
```

## 关联API

- [`asc::std::allocator_traits`](allocator_traits.md)
- [本头文件的接口列表](asc_std_memory.md)
