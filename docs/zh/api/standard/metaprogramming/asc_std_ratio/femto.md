# asc::std::femto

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

头文件路径为：`<asc/std/ratio>`。

`asc::std::femto`是国际单位制前缀的比例类型，换算到基本单位时乘以 `10^-15`。

标准语义参考：[cppreference `ratio`](https://en.cppreference.com/w/cpp/header/ratio)。

## 声明

```cpp
namespace asc::std {
using femto = ratio<1LL, 1000000000000000LL>;
} // namespace asc::std
```

## 约束说明

这是已经定义的类型别名，直接用作模板实参即可。读取 `num` 和 `den` 可分别得到该单位换算因子的分子和分母。

## 调用示例

### SIMT 编程：将 femto 单位换算为 atto 单位

每项数据表示以 femto 为前缀的秒量。两个比例类型在编译期相除，得到转换为 atto 单位的有理系数 1000/1。 一维网格覆盖实际元素数，尾部线程直接返回。

```cpp
#include <asc/std/ratio>

__global__ void apply_femto(const float* input, float* output, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    using scale = asc::std::ratio_divide<asc::std::femto, asc::std::atto>;
    constexpr float factor = static_cast<float>(scale::num) / static_cast<float>(scale::den);
    output[i] = input[i] * factor;
}
```

### SIMD 编程：将 femto 单位换算为 atto 单位的连续块处理

每项数据表示以 femto 为前缀的秒量。两个比例类型在编译期相除，得到转换为 atto 单位的有理系数 1000/1。 每核一次将 8 个 float 搬入本地缓冲区，在向量寄存器内乘以同一系数。

```cpp
#include <asc/std/ratio>
#include "c_api/asc_simd.h"

__simd_vf__ inline void scale_femto_tile(__ubuf__ float* values, float gain)
{
    unsigned n = 8;
    vector_bool active = asc_update_mask_b32(n);
    vector_float x, scaled;
    asc_loadalign(x, values);
    asc_mul_scalar(scaled, x, gain, active);
    asc_storealign(values, scaled, active);
}

__global__ __vector__ void apply_femto_tile(__gm__ float* input,
                                           __gm__ float* output)
{
    asc_init();
    const unsigned tile = block_idx;
    using scale = asc::std::ratio_divide<asc::std::femto, asc::std::atto>;
    constexpr float gain = static_cast<float>(scale::num) / static_cast<float>(scale::den);
    __ubuf__ float values[8];
    asc_copy_gm2ub(values, input + 8 * tile, sizeof(values));
    asc_sync_notify(PIPE_MTE2, PIPE_V, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_V, EVENT_ID0);
    scale_femto_tile(values, gain);
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 8 * tile, values, sizeof(values));
    asc_sync();
}
```

## 关联API

- [本头文件的接口列表](asc_std_ratio.md)
