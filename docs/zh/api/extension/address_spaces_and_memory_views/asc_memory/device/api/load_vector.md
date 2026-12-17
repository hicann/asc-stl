# `asc::load_vector`

## 产品支持情况

昇腾 950PR / 950DT，AIV 控制侧或原型标注的 VF 上下文。

## 功能说明

有效 lane i 从 UB 的 offset + i × stride 处读取一个元素。

头文件 `<asc/memory>`。实验接口要求将 `experimental/include` 放在 `include` 之前。

## 声明

```cpp
template <class T>
__simd_callee__ vector_value<T> load_vector(
    asc::std::span<__ubuf__ const T> src, asc::std::size_t offset, asc::std::ptrdiff_t stride, vector_mask active) noexcept;
```

## 参数说明

| 参数 | 含义 |
| --- | --- |
| `src` | 提供输入元素的寄存器或视图。 |
| `offset` | 从视图首元素起算的元素偏移。 |
| `stride` | 相邻 lane 地址之间相差的元素数。 |
| `active` | 本次参与运算的 lane 掩码，宽度与输入元素一致。 |

## 返回值说明

返回承载结果的向量寄存器。

## 约束说明

读写 UB 前须完成输入搬运，所有有效位置都应落在视图范围内。

## 调用示例

### 调用场景

下面的 VF 从 UB 中交错存放的两个 32 位通道取出第一个通道。调用方先将输入搬入 UB，每次传入至多一个寄存器的输出元素数。对最后一个不完整的数据块，掩码只选择实际的像素。

```cpp
#include <asc/memory>
#include <c_api/asc_simd.h>

#if defined(__NPU_ARCH__)
__simd_vf__ inline void extract_first_channel(__ubuf__ const float* input, __ubuf__ float* output, unsigned pixels)
{
    asc::std::span<__ubuf__ const float> pairs(input, 2 * pixels);
    asc::std::span<__ubuf__ float> channel(output, pixels);
    auto active = asc::first_n_mask<float>(pixels);
    auto first = asc::load_vector(pairs, 0, 2, active);
    asc::store_vector(channel, 0, 1, first, active);
}
#endif
```

[完整场景](../registers.md)

### 从交错的双通道图像提取 R 通道

AIV 每块处理最多 128 个像素。rg_tile 以 (count, 2) 描述交错的 R、G 分量，r_tile 是长度为 count 的独立输出。两者在控制段隐式转换为标准 span，地址仍在 UB。GM 输入占 2 × pixels 个 float，输出占 pixels 个，两个缓冲区分开。非空输入启动 ceil(pixels / 128) 个块。搬入后通过 MTE2 到 V 的事件交接，在向量写完成后再交给 MTE3。对 67 个像素，VF 分别启用 64 和 3 个位置。

```cpp
#include <asc/memory>
#include <c_api/asc_simd.h>
#include <tensor_api/tensor.h>

constexpr unsigned tile_pixels = 128;

#if defined(__NPU_ARCH__)
__simd_vf__ inline void extract_r_vf(__ubuf__ const float* input, __ubuf__ float* output, unsigned pixels)
{
    asc::std::span<__ubuf__ const float> pairs(input, 2 * pixels);
    asc::std::span<__ubuf__ float> red(output, pixels);
    constexpr unsigned lanes = 64;  // One 256-byte register of float on Ascend 950.
    for (unsigned i = 0; i < pixels; i += lanes) {
        const unsigned remaining = pixels - i;
        auto active = asc::first_n_mask<float>(remaining < lanes ? remaining : lanes);
        auto r = asc::load_vector(pairs, 2 * i, 2, active);
        asc::store_vector(red, i, 1, r, active);
    }
}
#endif

extern "C" __global__ __vector__ void extract_r(__gm__ float* input, __gm__ float* output, unsigned pixels)
{
#if defined(__NPU_ARCH__)
    namespace te = asc::te;
    const auto first = static_cast<unsigned long long>(block_idx) * tile_pixels;
    if (first >= pixels) return;
    const unsigned remaining = pixels - static_cast<unsigned>(first);
    const unsigned count = remaining < tile_pixels ? remaining : tile_pixels;

    auto rg_tile = te::make_tensor(te::make_mem_ptr<te::location::ub, float>(0),
        te::make_shape(count, 2), te::make_stride(2, te::_1{}));
    auto r_tile = te::make_tensor(te::make_mem_ptr<te::location::ub, float>(2 * tile_pixels * sizeof(float)),
        te::make_shape(count), te::make_stride(te::_1{}));
    asc::std::span pairs = rg_tile;
    asc::std::span red = r_tile;

    asc_copy_gm2ub(pairs.data(), input + 2 * first, pairs.size_bytes());
    asc_sync_notify(PIPE_MTE2, PIPE_V, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_V, EVENT_ID0);
    asc_vf_call<extract_r_vf>(pairs.data(), red.data(), count);
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + first, red.data(), red.size_bytes());
#endif
}
```

[完整场景](../registers.md)

## 关联 API

- [头文件声明](../../../../../../../../experimental/include/asc/__memory/vector_access.h)
- [寄存器索引与带步幅的读写](../registers.md)
- [Tensor API · load_gather](https://asc.gitcode.com/api/SIMD-API/tensor_api/reg_vector_compute/register_load/load_gather.html)
