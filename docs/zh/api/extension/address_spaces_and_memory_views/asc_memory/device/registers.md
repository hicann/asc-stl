# 寄存器索引与带步幅的读写

## 产品支持情况

- Ascend 950PR、950DT 系列。

## 功能说明

头文件为 `<asc/memory>`。在 SIMD VF 中用寄存器提供索引或步幅，并用掩码选择参与操作的元素。

## 函数原型

```cpp
namespace asc {
template <class T, class Index>
__simd_callee__ vector_value<T> gather(
    asc::std::span<__ubuf__ const T> src, vector_value<Index> indices, vector_mask active) noexcept;
template <class T, class Index>
__simd_callee__ void scatter(
    asc::std::span<__ubuf__ T> dst, vector_value<Index> indices, vector_value<T> value, vector_mask active) noexcept;
template <class T>
__simd_callee__ vector_value<T> load_vector(
    asc::std::span<__ubuf__ const T> src, asc::std::size_t offset, asc::std::ptrdiff_t stride, vector_mask active) noexcept;
template <class T>
__simd_callee__ void store_vector(asc::std::span<__ubuf__ T> dst, asc::std::size_t offset, asc::std::ptrdiff_t stride,
    vector_value<T> value, vector_mask active) noexcept;
template <class T>
__simd_callee__ vector_value<T> load_interleaved_zero(
    asc::std::span<__ubuf__ const T> src, asc::std::size_t offset, vector_mask active) noexcept;

template <class Dependency>
__simd_callee__ void vector_memory_barrier(Dependency kind) noexcept;
}  // namespace asc
```

## 参数说明

| 参数 | 说明 |
| --- | --- |
| src、dst、value | 只读 UB 视图、可写 UB 视图、待写寄存器。 |
| indices、offset、stride | 索引寄存器、起始元素号和相邻元素间距。负步幅表示按下标递减的顺序读取。 |
| active、kind | `active` 选中参与读写的元素，`kind` 指定屏障要约束的访存依赖类型。 |

## 返回值说明

读取操作返回 vector_value<T>；写入和屏障没有返回值。

## 约束说明

这些接口接收动态长度的标准 span。固定长度视图可先转换为元素类型相同的动态长度视图。

选中的元素必须在视图内。索引元素宽度须与原生索引宽度匹配。此页使用 <asc/simd_types> 的掩码和 32 位索引。

### 与 Tensor API 的对应关系

使用 CMake 目标 `asc_stl_experimental` 时，配置阶段用 ASC 编译器包含官方聚合头 `<tensor_api/experimental/vector_ops.h>`，并编译一次同时调用 `load_gather` 和 `store_scatter` 的设备代码。这样可以适配不同版本中这两个函数所在头文件的变化。更换 SDK 或额外的头文件目录后，重新运行 CMake 配置即可。单独使用头文件时默认走 C API，使用其他构建系统的工程可在同样的[编译探测](../../../../../../../experimental/cmake/probe_te_indexed_access.asc)通过后为设备编译定义 `asc_stl_lib_experimental_has_te_indexed_access=1`。

使用当前实验版头文件并启用 Tensor API 时，请先包含 `<asc/numeric>`，再包含 `<asc/memory>`，使编译器在解析索引读写模板时能看到 `asc::as_tensor` 的声明。

探测通过后，`gather` 和 `scatter` 对 32 字节对齐的 UB 起点以及官方支持的元素类型使用 `asc::te::experimental::load_gather`（元素索引模式）和 `store_scatter`。支持的元素类型为 8/16/32 位有符号或无符号整数、`half`、`bfloat16_t` 和 `float`。写回时，`active` 成为源 `reg_tensor` 的写掩码。有效的写入下标须互不重复。

子视图起点未达到该对齐要求、类型由原接口单独支持，或编译探测未通过时，沿用 `asc_gather`、`asc_scatter`。`offset` 和 `stride` 按元素计。固定步长接口用 `asc_arange`、`asc_mul_scalar`、`asc_add_scalar` 生成索引寄存器，再执行对应的读写。

`vector_memory_barrier(VST_VLD)` 在 SDK 提供向量同步头时调用 `mem_bar<mem_type::vec_store, mem_type::vec_load>()`。其他依赖继续交给 `asc_mem_bar`。`wait_memory` 在提供数据屏障头时调用 `asc::te::sync_data_barrier`，其余版本使用 `asc_sync_data_barrier`。

## 调用示例

下面的 VF 从 UB 中交错存放的两个 32 位通道取出第一个通道。调用方先将输入搬入 UB，每次传入至多一个寄存器的输出元素数。对最后一个不完整的数据块，掩码只选择实际的像素。

```cpp
#include <asc/numeric>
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

输入为 `[R0,G0,R1,G1,R2,G2]` 且 `pixels == 3` 时，输出为 `[R0,R1,R2]`。

## 从交错的双通道图像提取 R 通道

AIV 每块处理最多 128 个像素。rg_tile 以 (count, 2) 描述交错的 R、G 分量，r_tile 是长度为 count 的独立输出。两者在控制段隐式转换为标准 span，地址仍在 UB。GM 输入占 2 × pixels 个 float，输出占 pixels 个，两个缓冲区分开。非空输入启动 ceil(pixels / 128) 个块。搬入后通过 MTE2 到 V 的事件交接，在向量写完成后再交给 MTE3。对 67 个像素，VF 分别启用 64 和 3 个位置。

```cpp
#include <asc/numeric>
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

## 关联API

- [本头文件的接口列表](../device_apis.md)

## 逐项 API 参考

- [`gather`](api/gather.md)
- [`load_interleaved_zero`](api/load_interleaved_zero.md)
- [`load_vector`](api/load_vector.md)
- [`scatter`](api/scatter.md)
- [`store_vector`](api/store_vector.md)
- [`vector_memory_barrier`](api/vector_memory_barrier.md)
