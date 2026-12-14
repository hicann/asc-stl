# asc::std::destroying_delete_t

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

`asc::std::destroying_delete_t`提供可用于普通重载选择的空标签类型。从C++17起，标签类型与对应对象`asc::std::destroying_delete`均可使用。

标准语义参考：[cppreference `new`](https://en.cppreference.com/w/cpp/header/new)。

## 声明

```cpp
namespace asc::std {
struct destroying_delete_t {
    explicit destroying_delete_t() = default;
};
} // namespace asc::std
```

## 约束说明

- 标签的声明不执行对象销毁或内存释放。
- 编译器销毁型delete机制受语言及Host标准类型规则约束；本库标签不为C++17增加该语言机制，也不承诺替代编译器要求的Host标准类型。

## 调用示例

### SIMD 编程：按标签提交行峰值

显式构造标签选择结束操作。归并两个峰值后，调用方提供的完成函数负责析构并回写行峰值。输入 [2,8,9,4] 输出 [8,9]。

输入将各分块的两个 int 连续存放，输出每块一个结果；两者独立且首地址按 32 字节对齐。每个矢量核把最多 8 对输入一次搬入 UB，在本核处理记录后批量写回。11 个分块启动 2 个核，分别处理 8 对和 3 对，尾核只写 3 个结果。

```cpp
#include <asc/std/new>
#include "c_api/asc_simd.h"
#include <asc/std/type_traits>

namespace destroying_delete_t_tiles_simd_detail {
struct Peak {
    int value;
    int* result;
    __aicore__ ~Peak() { *result = value; }
};
__aicore__ void finish(Peak* peak, asc::std::destroying_delete_t)
{
    peak->~Peak();
}

__aicore__ int process(int a, int b)
{
    static_assert(!asc::std::is_constructible_v<asc::std::destroying_delete_t, int>);
    int committed = 0;
    alignas(Peak) unsigned char bytes[sizeof(Peak)];
    auto* peak = ::new (static_cast<void*>(bytes)) Peak{a > b ? a : b, &committed};
    const asc::std::destroying_delete_t tag{};
    finish(peak, tag);
    return committed;
}
}

__global__ __vector__ void destroying_delete_t_tiles_simd(__gm__ int* input, __gm__ int* output, unsigned tiles)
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
        results[i] = destroying_delete_t_tiles_simd_detail::process(pairs[2 * i], pairs[2 * i + 1]);
    }
    asc_sync_notify(PIPE_S, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_S, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm_align(output + first, results, count * sizeof(int));
    asc_sync();
}
```

### SIMT 编程：按标签提交行峰值

显式构造标签选择结束操作。归并两个峰值后，调用方提供的完成函数负责析构并回写行峰值。输入 [2,8,9,4] 输出 [8,9]。

每个 SIMT 线程处理一个分块，网格覆盖 tiles 个分块。 每个分块读取连续两个 int，所有局部记录均归该次调用所有。空输入只需传入 tiles = 0。

```cpp
#include <asc/std/new>
#include <asc/std/type_traits>
#include "simt_api/asc_simt.h"

namespace destroying_delete_t_tiles_simt_detail {
struct Peak {
    int value;
    int* result;
    CANN_ASC_STL_SIMT_API ~Peak() { *result = value; }
};
CANN_ASC_STL_SIMT_API void finish(Peak* peak, asc::std::destroying_delete_t)
{
    peak->~Peak();
}

CANN_ASC_STL_SIMT_API int process(int a, int b)
{
    static_assert(!asc::std::is_constructible_v<asc::std::destroying_delete_t, int>);
    int committed = 0;
    alignas(Peak) unsigned char bytes[sizeof(Peak)];
    auto* peak = ::new (static_cast<void*>(bytes)) Peak{a > b ? a : b, &committed};
    const asc::std::destroying_delete_t tag{};
    finish(peak, tag);
    return committed;
}
}

__global__ void destroying_delete_t_tiles_simt(const int* input, int* output, unsigned tiles)
{
    const unsigned tile = blockIdx.x * blockDim.x + threadIdx.x;
    if (tile < tiles) {
        output[tile] = destroying_delete_t_tiles_simt_detail::process(input[2 * tile], input[2 * tile + 1]);
    }
}
```

## 关联API

- [本头文件的接口列表](asc_std_new.md)
