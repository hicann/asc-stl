# asc::std::nothrow_t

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

头文件路径为：`<asc/std/new>`。

该标签类型可作为函数参数，标识调用方约定的失败处理方式。具体行为由接收标签的函数实现。

标准语义参考：[cppreference `new`](https://en.cppreference.com/w/cpp/header/new)。

## 声明

```cpp
namespace asc::std {
struct nothrow_t {
    explicit nothrow_t() = default;
};
} // namespace asc::std
```

## 约束说明

- 该类型与编译器或宿主标准库的同名类型不同。本头文件没有接收此标签的动态分配重载。

## 调用示例

### SIMD 编程：显式选择可失败的通道查找

具名 nothrow_t 或临时标签都可选择查找重载。下标超出长度时返回空指针。输入 [3,1,5,2] 输出 [12,10]。

输入将各分块的两个 int 连续存放，输出每块一个结果；两者独立且首地址按 32 字节对齐。每个矢量核把最多 8 对输入一次搬入 UB，在本核处理记录后批量写回。11 个分块启动 2 个核，分别处理 8 对和 3 对，尾核只写 3 个结果。

```cpp
#include <asc/std/new>
#include "c_api/asc_simd.h"
#include <asc/std/type_traits>

namespace nothrow_t_tiles_simd_detail {
__aicore__ const int* find_scale(const int* scales, int index, asc::std::nothrow_t)
{
    return index >= 0 && index < 2 ? scales + index : nullptr;
}

__aicore__ int process(int a, int b)
{
    static_assert(!asc::std::is_constructible_v<asc::std::nothrow_t, int>);
    const int scales[] = {2, 4};
    const asc::std::nothrow_t checked{};
    const int* scale = find_scale(scales, b, checked);
    const int* fallback = find_scale(scales, 0, asc::std::nothrow_t{});
    return a * (scale ? *scale : *fallback);
}
}

__global__ __vector__ void nothrow_t_tiles_simd(__gm__ int* input, __gm__ int* output, unsigned tiles)
{
    asc_init();
    const unsigned first = 8 * block_idx;
    if (first >= tiles) { return; }
    const unsigned count = tiles - first < 8 ? tiles - first : 8;
    __ubuf__ int pairs[16];
    __ubuf__ int results[8];
    asc_copy_gm2ub_align(pairs, input + 2 * first, 2 * count * sizeof(int));
    asc_sync_notify(PIPE_MTE2, PIPE_S, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_S, EVENT_ID0);

    for (unsigned i = 0; i < count; ++i) {
        results[i] = nothrow_t_tiles_simd_detail::process(pairs[2 * i], pairs[2 * i + 1]);
    }
    asc_sync_notify(PIPE_S, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_S, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm_align(output + first, results, count * sizeof(int));
    asc_sync();
}
```

### SIMT 编程：显式选择可失败的通道查找

具名 nothrow_t 或临时标签都可选择查找重载。下标超出长度时返回空指针。输入 [3,1,5,2] 输出 [12,10]。

每个 SIMT 线程处理一个分块，网格覆盖 tiles 个分块。 每个分块读取连续两个 int，所有局部记录均归该次调用所有。空输入只需传入 tiles = 0。

```cpp
#include <asc/std/new>
#include <asc/std/type_traits>
#include "simt_api/asc_simt.h"

namespace nothrow_t_tiles_simt_detail {
CANN_ASC_STL_SIMT_API const int* find_scale(const int* scales, int index, asc::std::nothrow_t)
{
    return index >= 0 && index < 2 ? scales + index : nullptr;
}

CANN_ASC_STL_SIMT_API int process(int a, int b)
{
    static_assert(!asc::std::is_constructible_v<asc::std::nothrow_t, int>);
    const int scales[] = {2, 4};
    const asc::std::nothrow_t checked{};
    const int* scale = find_scale(scales, b, checked);
    const int* fallback = find_scale(scales, 0, asc::std::nothrow_t{});
    return a * (scale ? *scale : *fallback);
}
}

__global__ void nothrow_t_tiles_simt(const int* input, int* output, unsigned tiles)
{
    const unsigned tile = blockIdx.x * blockDim.x + threadIdx.x;
    if (tile < tiles) {
        output[tile] = nothrow_t_tiles_simt_detail::process(input[2 * tile], input[2 * tile + 1]);
    }
}
```

以下示例应编译失败。

```cpp
#include <asc/std/new>
#include <asc/std/type_traits>

extern "C" __global__ __vector__ void rejected_example_new_nothrow_t(__gm__ int* out)
{
    void* ptr = ::operator new(sizeof(int), asc::std::nothrow);
    out[0] = ptr != nullptr;
}
```

## 关联API

- [本头文件的接口列表](asc_std_new.md)
