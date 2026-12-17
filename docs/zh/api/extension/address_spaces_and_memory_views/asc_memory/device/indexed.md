# Tensor 视图与 UB 索引访存

## 产品支持情况

昇腾 950PR、950DT。Tensor 转换需要在 AIV 设备侧包含 `<asc/memory>` 和 SDK 的 `<tensor_api/tensor.h>`。

## 功能说明

`asc::std::span elements = tensor;` 从连续的 `asc::te::global_tensor` 或 UB 中的 `asc::te::local_tensor` 构造动态长度视图。编译器从物理指针推导 `__gm__` 或 `__ubuf__` 及元素的 const 限定。也可以将张量直接传给形参类型已确定为相应动态 `span` 的函数。底层内存须在视图使用期间有效。

## 函数原型

下列声明省略模板约束。

```cpp
// asc::std::span<T, asc::std::dynamic_extent>
template <class Tensor>
__aicore__ span(const Tensor& tensor) noexcept;

namespace asc {
template <class T, asc::std::size_t N>
__aicore__ auto as_tensor(asc::std::span<__gm__ T, N> src) noexcept;
template <class T, asc::std::size_t N>
__aicore__ constexpr auto as_tensor(asc::std::span<__ubuf__ T, N> src) noexcept;

template <class T, class Index>
__aicore__ status gather(asc::std::span<__ubuf__ T> dst, asc::std::span<__ubuf__ const T> src,
    asc::std::span<__ubuf__ const Index> indices) noexcept;
template <class T, class Index>
__aicore__ status scatter(asc::std::span<__ubuf__ T> dst, asc::std::span<__ubuf__ const T> src,
    asc::std::span<__ubuf__ const Index> indices) noexcept;
template <memory_space Space>
__aicore__ void wait_memory() noexcept;
}
```

## 参数说明

| 参数 | 含义 |
| --- | --- |
| tensor | 连续的 GM 或 UB 张量。 |
| src、dst | 输入与输出视图。 |
| indices | 按访问顺序给出的 UB 整数索引。 |
| Space | 需要等待的存储空间。 |

## 返回值说明

`gather` 在 AIV 控制段执行 `dst[i] = src[indices[i]]`，`scatter` 执行 `dst[indices[i]] = src[i]`。传入动态长度 UB 视图及整数索引。目标或源的可用元素数不足时返回 `insufficient_storage`；下标越界或 `scatter` 写入重复位置时返回 `invalid_argument`。这些错误发生时目标保持原值。成功返回的 `status` 满足 `success()`。用 `wait_memory<asc::memory_space::global>()` 或 `wait_memory<asc::memory_space::unified_buffer>()` 等待相应空间的访存完成。

## 约束说明

- 一维张量要求单位步长。静态非单位步长在编译期排除，动态步长不为 1 或长度为负时得到空视图。
- 多维张量按行优先顺序展平，各轴的长度、步长均须为标量。长度为 1 的轴允许任意步长。长度为 0 时得到保留起点的零长度视图。填充、转置等不连续布局、负长度或元素数乘积溢出时得到空视图。
- 固定长度目标、嵌套布局、L1 等其他存储空间和半字节寻址的打包元素在编译期排除。只读张量只能转换为只读视图。
- `asc::as_tensor(src)` 将静态或动态长度的 GM/UB 视图转换为一维、单位步长的官方张量，保留起点、元素个数和读写权限。两个方向均不复制元素。

## 调用示例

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

在 UB 内重排通道时，输入、输出和索引占用互不重叠的区域。输入为 RGB 三个通道，索引表为 `{2, 1, 0}` 时，输出按 BGR 排列。

```cpp
#include <asc/memory>

#if defined(__NPU_ARCH__)
__aicore__ inline asc::status reorder_channels(__ubuf__ float* dst, __ubuf__ const float* src,
    __ubuf__ const unsigned* order, unsigned channels)
{
    return asc::gather(asc::std::span(dst, channels), asc::std::span(src, channels),
        asc::std::span(order, channels));
}
#endif
```

## 按逆映射写回通道

当映射表给出每个源通道的目标位置时，选用标量 scatter 重载。src=[R,G,B] 且 to=[2,0,1] 时，dst 得到 [G,B,R]。三个 UB 区域相互独立。重复或越界的目标索引使调用返回 invalid_argument，目标保持原值。

```cpp
#include <asc/memory>

#if defined(__NPU_ARCH__)
__aicore__ inline asc::status map_channels(__ubuf__ float* dst, __ubuf__ const float* src,
                                           __ubuf__ const unsigned* to, unsigned channels)
{
    return asc::scatter(asc::std::span(dst, channels), asc::std::span(src, channels),
                        asc::std::span(to, channels));
}
#endif
```

## 关联 API

[make_tensor](https://asc.gitcode.com/api/SIMD-API/tensor_api/tensor/make_tensor.html) · [make_mem_ptr](https://asc.gitcode.com/api/SIMD-API/tensor_api/tensor/make_mem_ptr.html) · [本头文件的接口列表](../device_apis.md)

## 逐项 API 参考

- [`as_tensor`](api/as_tensor.md)
- [`gather`](api/gather.md)
- [`scatter`](api/scatter.md)
- [`span`](api/span.md)
- [`wait_memory`](api/wait_memory.md)
