# asc::std::pointer_traits::difference_type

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

`asc::std::pointer_traits::difference_type`标识迭代器距离的有符号类型。

标准语义参考：[cppreference `memory`](https://en.cppreference.com/w/cpp/header/memory)。

## 声明

以下用公开特征查询实际类型；queried_type是示例名称，不是额外的公开成员。

差值类型：泛型指针优先使用`Ptr::difference_type`，否则为`ptrdiff_t`；原始指针特化为`ptrdiff_t`。

```cpp
template<class Ptr>
using queried_type = typename asc::std::pointer_traits<Ptr>::difference_type;
```

## 约束说明

- 差值类型：泛型指针优先使用`Ptr::difference_type`，否则为`ptrdiff_t`；原始指针特化为`ptrdiff_t`。
- 指针类型必须可提取元素类型，并满足所查询成员的要求；类型查询不访问对象或分配存储。

## 调用示例

### SIMD 编程：解析分块句柄

自定义 Handle 保留分块数据指针，pointer_traits 可从其首个模板参数推导元素类型。两个元素位于同一数组。由此得到该行需要从输入发布到输出的有效元素数。

每个矢量核处理一行。输入和输出行均占 8 个 int（32 字节），首地址按 32 字节对齐且缓冲区独立。lengths 中每行两个非负长度，和不超过 8。例如 [5,3] 搬运完整的 32 字节，[1,2] 只搬运前 12 字节，[0,0] 跳过该行。输出行中其余元素保留调用前的值。

```cpp
#include <asc/std/memory>
#include "c_api/asc_simd.h"

namespace pointer_traits_difference_type_record_simd_detail {
template<class T>
struct Handle {
    T* raw;
    __aicore__ T* operator->() const noexcept { return raw; }
    __aicore__ static Handle pointer_to(T& value) noexcept { return {asc::std::addressof(value)}; }
};

__aicore__ int valid_length(int a, int b)
{
    using Traits = asc::std::pointer_traits<Handle<int>>;
    int lengths[2] = {a, b};
    auto handle = Traits::pointer_to(lengths[0]);
    auto* base = asc::std::to_address(handle);
    const Traits::difference_type offset = asc::std::addressof(lengths[1]) - base;
    return base[0] + base[offset];
}
}

__global__ __vector__ void pointer_traits_difference_type_record_simd(
    __gm__ int* input, __gm__ const int* lengths, __gm__ int* output, unsigned rows)
{
    asc_init();
    const unsigned row = block_idx;
    if (row >= rows) { return; }
    const int count = pointer_traits_difference_type_record_simd_detail::valid_length(lengths[2 * row], lengths[2 * row + 1]);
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

### SIMT 编程：解析分块句柄

自定义 Handle 保留分块数据指针，pointer_traits 可从其首个模板参数推导元素类型。两个元素位于同一数组。每个线程写出自身分块的有效长度。输入 [4,3,5,1] 输出 [7,6]。

网格至少覆盖 tiles 个线程，每个线程独立管理自身局部存储。 每块输入为相邻的两个非负长度，输出与输入分开存放。

```cpp
#include <asc/std/memory>
#include "simt_api/asc_simt.h"

namespace pointer_traits_difference_type_record_simt_detail {
template<class T>
struct Handle {
    T* raw;
    CANN_ASC_STL_SIMT_API T* operator->() const noexcept { return raw; }
    CANN_ASC_STL_SIMT_API static Handle pointer_to(T& value) noexcept { return {asc::std::addressof(value)}; }
};

CANN_ASC_STL_SIMT_API int valid_length(int a, int b)
{
    using Traits = asc::std::pointer_traits<Handle<int>>;
    int lengths[2] = {a, b};
    auto handle = Traits::pointer_to(lengths[0]);
    auto* base = asc::std::to_address(handle);
    const Traits::difference_type offset = asc::std::addressof(lengths[1]) - base;
    return base[0] + base[offset];
}
}

__global__ void pointer_traits_difference_type_record_simt(const int* input, int* output, unsigned tiles)
{
    const unsigned tile = blockIdx.x * blockDim.x + threadIdx.x;
    if (tile < tiles) {
        output[tile] = pointer_traits_difference_type_record_simt_detail::valid_length(input[2 * tile], input[2 * tile + 1]);
    }
}
```

## 关联API

- [`asc::std::pointer_traits`](pointer_traits.md)
- [本头文件的接口列表](asc_std_memory.md)
