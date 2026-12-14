# CANN_ASC_STL_HAS_SPAN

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

包含 `<asc/std/version>` 后，检查 `CANN_ASC_STL_HAS_SPAN` 可以判断当前配置能否用 `span` 访问一段连续元素。

## 声明

这是一个无参数的整型宏。从 C++17 起可在 `#if` 中直接写宏名。

## 约束说明

本版本在 C++17 和 C++20 下均将该宏定义为 1。

## 调用示例

### SIMT

为分块宽度和固定的边界元素建立只读视图，计算含边界的总跨度。 输入 [2, 0, 7]，输出 [3, 1, 8]。

```cpp
#include <asc/std/version>
#include <asc/std/cstddef>
#if CANN_ASC_STL_HAS_SPAN
#include <asc/std/span>
#endif

__global__ void select_has_span(const int* input, int* output, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    const int extents[] = {input[row], 1};
#if CANN_ASC_STL_HAS_SPAN
    const asc::std::span<const int, 2> widths(extents);
    output[row] = widths.front() + widths.back();
#else
    output[row] = extents[0] + extents[1];
#endif
}
```

### SIMD

每个核将 GM 行宽与固定的 1 个边界元素组成局部数组。能力开启时用局部 span 求跨度，再把跨度广播给 8 个分片；禁用时使用相同的数组索引。输入 2、0、7 分别产生 8 个 3、1、8。输出按 32 字节对齐。

```cpp
#include <asc/std/version>
#include <asc/std/cstddef>
#if CANN_ASC_STL_HAS_SPAN
#include <asc/std/span>
#endif
#include "c_api/asc_simd.h"

__simd_vf__ inline void publish_width(__ubuf__ int* dst, int width)
{
    unsigned lanes = 8;
    const vector_bool mask = asc_update_mask_b32(lanes);
    vector_int32_t value;
    asc_duplicate_scalar(value, width, mask);
    asc_storealign(dst, value, mask);
}

__global__ __vector__ void publish_versioned_pitch(__gm__ int* input, __gm__ int* output, unsigned count)
{
    asc_init();
    const auto row = static_cast<asc::std::size_t>(block_idx);
    if (row >= count) {
        return;
    }
    const int extents[] = {input[row], 1};
#if CANN_ASC_STL_HAS_SPAN
    const asc::std::span<const int, 2> dimensions(extents);
    const int pitch = dimensions.front() + dimensions.back();
#else
    const int pitch = extents[0] + extents[1];
#endif
    __ubuf__ int widths[8];
    publish_width(widths, pitch);
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 8 * row, widths, sizeof(widths));
    asc_sync();
}
```

## 关联API

- [语言模式与兼容性](../../../../guide/cpp_compatibility.md)
- [本头文件的接口列表](asc_std_version.md)
