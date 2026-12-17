# `asc::as_tensor`

## 产品支持情况

昇腾 950PR / 950DT，AIV 控制侧或原型标注的 VF 上下文。

## 功能说明

把 GM 或 UB span 转为共享同一存储的一维、步长为 1 的 Tensor API 视图。

头文件 `<asc/memory>`。实验接口要求将 `experimental/include` 放在 `include` 之前。

## 声明

```cpp
template <class T, asc::std::size_t Extent, asc::std::enable_if_t<detail::span_tensor_element<T>, int> = 0>
__aicore__ auto as_tensor(asc::std::span<__gm__ T, Extent> src) noexcept;

template <class T, asc::std::size_t Extent, asc::std::enable_if_t<detail::span_tensor_element<T>, int> = 0>
__aicore__ constexpr auto as_tensor(asc::std::span<__ubuf__ T, Extent> src) noexcept;
```

## 参数说明

| 参数 | 含义 |
| --- | --- |
| `src` | 提供输入元素的寄存器或视图。 |

## 返回值说明

GM 重载返回一维 te::global_tensor，UB 重载返回一维 te::local_tensor；两者都引用原先的元素。

## 约束说明

- 一维张量要求单位步长。静态非单位步长在编译期排除，动态步长不为 1 或长度为负时得到空视图。
- 多维张量按行优先顺序展平，各轴的长度、步长均须为标量。长度为 1 的轴允许任意步长。长度为 0 时得到保留起点的零长度视图。填充、转置等不连续布局、负长度或元素数乘积溢出时得到空视图。
- 固定长度目标、嵌套布局、L1 等其他存储空间和半字节寻址的打包元素在编译期排除。只读张量只能转换为只读视图。
- `asc::as_tensor(src)` 将静态或动态长度的 GM/UB 视图转换为一维、单位步长的官方张量，保留起点、元素个数和读写权限。两个方向均不复制元素。

## 调用示例

```cpp
#include <asc/memory>

#if defined(__NPU_ARCH__)
__aicore__ inline void set_first_channel(__ubuf__ float* channels, unsigned n, float gain)
{
    if (n == 0) return;
    auto tile = asc::as_tensor(asc::std::span(channels, n));
    tile[asc::te::make_coord(0)] = gain;
}
#endif
```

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

## 关联 API

- [头文件声明](../../../../../../../../experimental/include/asc/__memory/tensor_api.h)
- [Tensor 视图与 UB 索引访存](../indexed.md)
