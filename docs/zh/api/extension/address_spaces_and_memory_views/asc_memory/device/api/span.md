# `asc::std::span (Tensor)`

## 产品支持情况

昇腾 950PR / 950DT，AIV 控制侧或原型标注的 VF 上下文。

## 功能说明

从兼容的 GM 或 UB 张量隐式构造动态长度 span，保留地址空间和元素 const 属性。

头文件 `<asc/memory>`。实验接口要求将 `experimental/include` 放在 `include` 之前。

## 声明

```cpp
template <class Tensor, class Access = __span_detail::tensor_access<Tensor>,
        enable_if_t<is_convertible_v<typename Access::element_type (*)[], element_type (*)[]>, int> = 0>
    constexpr span(const Tensor& tensor) noexcept;
```

## 参数说明

| 参数 | 含义 |
| --- | --- |
| `tensor` | 共享存储的连续 GM 或 UB 张量。 |

## 约束说明

- 一维张量要求单位步长。静态非单位步长在编译期排除，动态步长不为 1 或长度为负时得到空视图。
- 多维张量按行优先顺序展平，各轴的长度、步长均须为标量。长度为 1 的轴允许任意步长。长度为 0 时得到保留起点的零长度视图。填充、转置等不连续布局、负长度或元素数乘积溢出时得到空视图。
- 固定长度目标、嵌套布局、L1 等其他存储空间和半字节寻址的打包元素在编译期排除。只读张量只能转换为只读视图。
- `asc::as_tensor(src)` 将静态或动态长度的 GM/UB 视图转换为一维、单位步长的官方张量，保留起点、元素个数和读写权限。两个方向均不复制元素。

## 调用示例

### 调用场景

下面的单核算子接收连续的 GM 矩阵，提取指定行到独立的输出缓冲区。输出至少容纳 `columns` 个元素。例如输入三行两列的矩阵 `[[1,2],[3,4],[5,6]]`，取第 1 行（从 0 计数）得到 `[3,4]`。

```cpp
#include <asc/memory>
#include <tensor_api/tensor.h>

extern "C" __global__ __vector__ void extract_row(
    __gm__ const float* input, __gm__ float* output, unsigned rows, unsigned columns, unsigned row)
{
#if defined(__NPU_ARCH__)
    namespace te = asc::te;
    if (row >= rows || columns == 0) {
        return;
    }
    auto matrix = te::make_tensor(te::make_mem_ptr<te::location::gm>(input),
        te::make_shape(rows, columns), te::make_stride(columns, te::_1{}));
    asc::std::span elements = matrix;
    if (elements.empty()) {
        return;
    }
    auto selected = asc::as_tensor(elements.subspan(static_cast<asc::std::size_t>(row) * columns, columns));
    for (unsigned col = 0; col < columns; ++col) {
        output[col] = selected[te::make_coord(col)];
    }
#endif
}
```

[完整场景](../indexed.md)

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

### 从 UB 张量构造

调整一个通道的增益。对 elements 的写入直接修改 tile 原先的 UB 存储。

```cpp
#include <asc/memory>
#include <tensor_api/tensor.h>

#if defined(__NPU_ARCH__)
__aicore__ inline void set_channel(__ubuf__ float* channels, unsigned n, unsigned i, float gain)
{
    auto tile = asc::as_tensor(asc::std::span<__ubuf__ float>(channels, n));
    asc::std::span<__ubuf__ float> elements = tile;
    if (i < elements.size()) elements[i] = gain;
}
#endif
```

## 关联 API

- [头文件声明](../../../../../../../../include/asc/std/span)
- [Tensor 视图与 UB 索引访存](../indexed.md)
