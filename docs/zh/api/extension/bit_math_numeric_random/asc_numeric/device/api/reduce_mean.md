# `asc::reduce_mean`

## 产品支持情况

昇腾 950PR / 950DT，AIV SIMD。

## 功能说明

求非空输入的算术平均值。整数视图的结果向零截断。

头文件 `<asc/numeric>`。实验接口要求将 `experimental/include` 放在 `include` 之前。

## 声明

```cpp
template <class T, class Input, class Output>
__aicore__ execution_status reduce_mean(Output dst, Input src, unsigned axis, asc::std::span<asc_stl_lib_simt_ubuf asc::std::byte>) noexcept;

template <class T>
__simd_callee__ vector_value<T> reduce_mean(vector_value<T> input, vector_mask active) noexcept;
```

## 参数说明

| 参数 | 含义 |
| --- | --- |
| `dst` | 接收结果的视图或参与累加的目标。 |
| `src` | 提供输入元素的寄存器或视图。 |
| `axis` | 从零起算的轴编号。 |
| `workspace` | 原型末尾未命名的 UB 字节视图。 |
| `input` | 提供输入元素的寄存器或视图。 |
| `active` | 本次参与运算的 lane 掩码，宽度与输入元素一致。 |

## 返回值说明

UB 重载返回 `execution_status`。`success()` 为真时可使用结果，失败时通过 `code()` 判断原因。轴号越界、目标维数不为 1 或目标长度与归约后的长度不符时返回 `invalid_argument`。轴号和目标维数有效，但输入维数超过 2 时返回 `unsupported`。失败时不改写输出。需要写出结果但归约轴长度为 0 时，也返回 `invalid_argument`。

寄存器规约的结果位于 lane 0。

## 约束说明

**寄存器归约。** `reduce_sum` 在位置 0 返回有效元素的和，其余位置为零，空掩码的和为零。`reduce_min/max` 在位置 0 返回极值，位置 1 保存首次取得该值的输入位置的原始位模式（浮点寄存器按同宽无符号整数读取该位置），其余位置为零。空掩码求最小值时位置 0 是整数上界或浮点正无穷，求最大值时是整数下界或浮点负无穷，此时没有有效索引。`reduce_mean` 要求至少一个有效位置，均值只读位置 0。即使输入位置 0 被屏蔽，也应从输出位置 0 取归约值。

显式模板参数 `T` 决定输入转换和累加类型。对 `[200,200]`，`reduce_mean<uint8_t>` 的和回绕为 144，均值为 72；`reduce_mean<uint32_t>` 得到 200。整数均值用实际轴长度作除数，负商向零截断。`inclusive_scan` 用 `dst` 的元素类型逐项累加并包含当前位置，例如 `[2,3,4]` 得到 `[2,5,9]`。

## 调用示例

对一行特征 [3,1,4,2] 进行规约，结果为 2.5。

### VF

在 VF 内处理 1 至 64 个连续元素，尾部由 active 掩码控制。

```cpp
#include <asc/numeric>

#if defined(__NPU_ARCH__)
__simd_vf__ inline void process_tile(__ubuf__ float* output,
    __ubuf__ const float* x_tile,
    unsigned n)
{
    const auto active = asc::first_n_mask<float>(n);
    const auto x = asc::load_vector(asc::std::span<asc_stl_lib_simt_ubuf const float>(x_tile, n), 0, 1, active);
    const auto result = asc::reduce_mean(x, active);
    asc::store_vector(asc::std::span<asc_stl_lib_simt_ubuf float>(output, 1), 0, 1, result, asc::first_n_mask<float>(1));
}
#endif
```

### UB

在 AIV 控制侧处理一个已经搬入 UB 的 tile。

```cpp
#include <asc/numeric>

#if defined(__NPU_ARCH__)
__aicore__ inline asc::execution_status process_tile(__ubuf__ float* output,
    __ubuf__ const float* samples,
    unsigned n)
{
    auto dst = asc::std::span(output, 1u);
    auto src = asc::std::span(samples, n);
    return asc::reduce_mean<float>(dst, src, 0, {});
}
#endif
```

## 关联 API

- [头文件声明](../../../../../../../../experimental/include/asc/__numeric/axis_reduce.h)
- [`<asc/numeric>` 实验接口](../../../../../../guide/experimental/numeric.md)
