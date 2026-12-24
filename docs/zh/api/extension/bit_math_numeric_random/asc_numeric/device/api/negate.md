# `asc::negate`

## 产品支持情况

昇腾 950PR / 950DT，AIV SIMD。

## 功能说明

逐元素取加法相反数。

头文件 `<asc/numeric>`。实验接口要求将 `experimental/include` 放在 `include` 之前。

## 声明

```cpp
template <class T>
__simd_callee__ vector_value<T> negate(vector_value<T> input, vector_mask active) noexcept;

template <class T>
__aicore__ void negate(asc::std::span<asc_stl_lib_simt_ubuf T> dst, asc::std::span<asc_stl_lib_simt_ubuf const T> x, asc::std::span<asc_stl_lib_simt_ubuf asc::std::byte>) noexcept;
```

## 参数说明

| 参数 | 含义 |
| --- | --- |
| `input` | 提供输入元素的寄存器或视图。 |
| `active` | 本次参与运算的 lane 掩码，宽度与输入元素一致。 |
| `dst` | 接收结果的视图或参与累加的目标。 |
| `x` | 按相同位置配对的操作数。 |
| `workspace` | 原型末尾未命名的 UB 字节视图。 |

## 返回值说明

返回承载结果的向量寄存器。

UB 重载返回 `void`，写入等长输出。定义 `asc_stl_lib_enable_device_assertions` 时，违反先决条件会终止执行。默认关闭检查。

## 约束说明

UB 的输入、输出长度须一致。最后一个字节视图可为空。

## 调用示例

反转残差方向，例如 [2,-3] 变为 [-2,3]。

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
    const auto result = asc::negate(x, active);
    asc::store_vector(asc::std::span<asc_stl_lib_simt_ubuf float>(output, n), 0, 1, result, active);
}
#endif
```

### UB

在 AIV 控制侧处理一个已经搬入 UB 的 tile。

```cpp
#include <asc/numeric>

#if defined(__NPU_ARCH__)
__aicore__ inline void process_tile(__ubuf__ float* output,
    __ubuf__ const float* samples,
    unsigned n)
{
    auto dst = asc::std::span(output, n);
    auto src = asc::std::span(samples, n);
    asc::negate(dst, src, {});
}
#endif
```

## 关联 API

- [头文件声明](../../../../../../../../experimental/include/asc/__numeric/elementwise.h)
- [`<asc/numeric>` 实验接口](../../../../../../guide/experimental/numeric.md)
