# `asc::reduce_max`

## 产品支持情况

昇腾 950PR / 950DT，AIV SIMD。

## 功能说明

求有效 lane 或指定轴上的最大值。

头文件 `<asc/numeric>`。实验接口要求将 `experimental/include` 放在 `include` 之前。

## 声明

```cpp
template <class T, class Input, class Output>
__aicore__ execution_status reduce_max(Output dst, Input src, unsigned axis, asc::std::span<asc_stl_lib_simt_ubuf asc::std::byte>) noexcept;

template <class T>
__simd_callee__ vector_value<T> reduce_max(vector_value<T> input, vector_mask active) noexcept;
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

读写 UB 前须完成输入搬运，所有有效位置都应落在视图范围内。

## 调用示例

对一行特征 [3,1,4,2] 进行规约，结果为 4。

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
    const auto result = asc::reduce_max(x, active);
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
    return asc::reduce_max<float>(dst, src, 0, {});
}
#endif
```

## 关联 API

- [头文件声明](../../../../../../../../experimental/include/asc/__numeric/axis_reduce.h)
- [`<asc/numeric>` 实验接口](../../../../../../guide/experimental/numeric.md)
