# asc::std::is_gteq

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

头文件路径为：`<asc/std/compare>`。

`asc::std::is_gteq` 计算 `value >= 0`，返回 bool，表示比较结果是否大于或等于零。

标准语义参考：[cppreference `compare`](https://en.cppreference.com/w/cpp/header/compare)。

## 函数原型

```cpp
namespace asc::std {
constexpr bool is_gteq(partial_ordering value) noexcept;
} // namespace asc::std
```

## 参数说明

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入 | 待检查的 `partial_ordering` 比较结果，例如 `partial_ordering::less`。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `bool` | 传入 `greater`、`equivalent` 时返回 `true`，其他结果返回 `false`。 |

## 约束说明

- `weak_ordering`和`strong_ordering`可隐式转换后传入；对`partial_ordering::unordered`，本函数返回`false`。

## 调用示例

### SIMT 编程：保留达到置信度阈值的检测框

每线程检查一个检测框的分数。分数大于或等于阈值时写 1，分数为 NaN 时比较无序，写 0。阈值取 0.5，输入 `[0.25,0.5,0.75,NaN]`，输出 `[0,1,1,0]`。

按一维网格启动至少 `count` 个线程。输入、输出使用独立缓冲区，超出任务数的线程直接返回。

```cpp
#include <asc/std/compare>
#include <asc/std/cstddef>

__global__ void keep_detection_scores(const float* scores, unsigned char* keep, unsigned count, float threshold)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const auto order = asc::std::compare_partial_order_fallback{}(scores[i], threshold);
    keep[i] = asc::std::is_gteq(order);
}
```

### SIMD 编程：按块生成置信度掩码

每个向量核读取一个块的置信度摘要，与阈值比较。标量判断结果决定本块八个位置统一填 1 或 0，向量函数负责填充。启动核数等于块数，输出独立、按 32 字节对齐，每块有 8 个 `float`。阈值为 0.5，输入摘要 `[0.5,0.25,NaN]` 时，三个输出块分别全为 1、0、0。

```cpp
#include <asc/std/compare>
#include <asc/std/cstddef>
#include "c_api/asc_simd.h"

__simd_vf__ inline void fill_confidence_tile(__ubuf__ float* tile, float flag)
{
    unsigned count = 8;
    vector_bool active = asc_update_mask_b32(count);
    vector_float values;
    asc_duplicate_scalar(values, flag, active);
    asc_storealign(tile, values, active);
}

__global__ __vector__ void make_confident_tiles(__gm__ const float* scores, __gm__ float* mask,
                                                float threshold)
{
    asc_init();
    const asc::std::size_t row = block_idx;
    const auto order = asc::std::compare_partial_order_fallback{}(scores[row], threshold);
    __ubuf__ float tile[8];
    fill_confidence_tile(tile, asc::std::is_gteq(order) ? 1.0f : 0.0f);
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(mask + 8 * row, tile, sizeof(tile));
    asc_sync();
}
```

## 关联API

- [本头文件的接口列表](asc_std_compare.md)
