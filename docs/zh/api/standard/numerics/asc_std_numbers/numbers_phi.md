# asc::std::numbers::phi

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

头文件路径为：`<asc/std/numbers>`。

`asc::std::numbers::phi` 表示黄金比例 (1 + √5)/2。这是声明为 `inline constexpr double` 的命名对象，其 binary64 值约为 1.6180339887498949。

标准语义参考：[cppreference `numbers`](https://en.cppreference.com/w/cpp/header/numbers)。

## 声明

```cpp
namespace asc::std::numbers {
inline constexpr double phi = 0x1.9e3779b97f4a7c15f39cc0605ceep+0;
}
```

## 约束说明

- C++17 和 C++20 均提供该对象，无模板实参或函数参数。该常量直接按双精度舍入；把同名的 `phi_v<float>` 转成 double 只能保留单精度近似值。
- Kernel 可在编译期读取命名常量并写出整数结果。950 的 BiSheng 编译器会拒绝在 AI Core 函数中用 GM 读入的 double 值执行乘法；该限制同样适用于 SIMT 编译。

## 调用示例

### SIMT 编程：从短边生成黄金比例锚框并按索引取样

输入保存锚框的短边长度。每个线程按一个有效索引选取输入并转换为对应的长边长度，输出顺序与索引顺序一致。例如 1 对应约 1.618034。

```cpp
#include <asc/std/numbers>

__global__ void long_anchor_sides_named_fp64(const float* input, const unsigned* indices,
                    float* output, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    constexpr float factor = static_cast<float>(asc::std::numbers::phi);
    output[i] = input[indices[i]] * factor;
}
```

### SIMD 编程：从短边生成黄金比例锚框的连续块处理

每个向量核处理连续 8 个 float，输入为锚框的短边长度，输出为对应的长边长度。把统一换算系数传给向量标量乘法，一次写回 32 字节。例如输入 1 对应约 1.618034。

```cpp
#include <asc/std/numbers>
#include "c_api/asc_simd.h"

__simd_vf__ inline void scale_numbers_phi_tile(__ubuf__ float* values, float gain)
{
    unsigned n = 8;
    vector_bool active = asc_update_mask_b32(n);
    vector_float x, scaled;
    asc_loadalign(x, values);
    asc_mul_scalar(scaled, x, gain, active);
    asc_storealign(values, scaled, active);
}

__global__ __vector__ void make_anchor_widths_named_fp64(__gm__ float* input,
                                           __gm__ float* output)
{
    asc_init();
    const unsigned tile = block_idx;
    constexpr float gain = static_cast<float>(asc::std::numbers::phi);
    __ubuf__ float values[8];
    asc_copy_gm2ub(values, input + 8 * tile, sizeof(values));
    asc_sync_notify(PIPE_MTE2, PIPE_V, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_V, EVENT_ID0);
    scale_numbers_phi_tile(values, gain);
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 8 * tile, values, sizeof(values));
    asc_sync();
}
```

## 关联API

- [本头文件的接口列表](asc_std_numbers.md)
