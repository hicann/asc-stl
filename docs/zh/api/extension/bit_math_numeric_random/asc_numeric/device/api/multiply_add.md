# `asc::multiply_add`

## 产品支持情况

昇腾 950PR / 950DT，AIV SIMD。

## 功能说明

寄存器形式计算 a × b + c。UB 形式把 a × b 累加到 dst。

头文件 `<asc/numeric>`。实验接口要求将 `experimental/include` 放在 `include` 之前。

## 声明

```cpp
template <class T>
__simd_callee__ vector_value<T> multiply_add(
    vector_value<T> a, vector_value<T> b, vector_value<T> c, vector_mask active) noexcept;

template <class T>
__aicore__ void multiply_add(asc::std::span<asc_stl_lib_simt_ubuf T> dst, asc::std::span<asc_stl_lib_simt_ubuf const T> a, asc::std::span<asc_stl_lib_simt_ubuf const T> b) noexcept;
```

## 参数说明

| 参数 | 含义 |
| --- | --- |
| `a` | 按相同位置配对的操作数。 |
| `b` | 按相同位置配对的操作数。 |
| `c` | 乘积上累加的第三个输入。 |
| `active` | 本次参与运算的 lane 掩码，宽度与输入元素一致。 |
| `dst` | 接收结果的视图或参与累加的目标。 |

## 返回值说明

返回承载结果的向量寄存器。

UB 重载返回 `void`，写入等长输出。定义 `asc_stl_lib_enable_device_assertions` 时，违反先决条件会终止执行。默认关闭检查。

## 约束说明

每个 `vector_value<T>` 保存一组元素，位置从 0 开始编号。逐元素算术在屏蔽位置写零，比较在对应结果位写假。`multiply_add` 计算 `a*b+c`，`scaled_add` 计算 `dst+x*factor`。

整数加、减、乘按元素宽度保留低位。`divide` 直接执行整数除法，调用方应保证除数非零且商可表示。需要检查数值结果时使用标量 `*_overflow`。`multiply_add` 计算 `dst[i] += a[i]*b[i]`，`scaled_add` 计算 `dst[i] += x[i]*factor`。两者均使用原有的 `dst[i]`，浮点接口不保证 FMA 的单次舍入。

## 调用示例

执行通道仿射校正。UB 形式先把偏置装入输出区，再累加样本乘增益的结果。

### VF

在 VF 内处理 1 至 64 个连续元素，尾部由 active 掩码控制。

```cpp
#include <asc/numeric>

#if defined(__NPU_ARCH__)
__simd_vf__ inline void process_tile(__ubuf__ float* output,
    __ubuf__ const float* x_tile,
    __ubuf__ const float* y_tile,
    __ubuf__ const float* bias_tile,
    unsigned n)
{
    const auto active = asc::first_n_mask<float>(n);
    const auto x = asc::load_vector(asc::std::span<asc_stl_lib_simt_ubuf const float>(x_tile, n), 0, 1, active);
    const auto y = asc::load_vector(asc::std::span<asc_stl_lib_simt_ubuf const float>(y_tile, n), 0, 1, active);
    const auto bias = asc::load_vector(asc::std::span<asc_stl_lib_simt_ubuf const float>(bias_tile, n), 0, 1, active);
    const auto result = asc::multiply_add(x, y, bias, active);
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
    __ubuf__ const float* reference,
    unsigned n)
{
    auto dst = asc::std::span(output, n);
    auto src = asc::std::span(samples, n);
    auto ref = asc::std::span(reference, n);
    asc::multiply_add(dst, src, ref);
}
#endif
```

## 关联 API

- [头文件声明](../../../../../../../../experimental/include/asc/__numeric/accumulate.h)
- [`<asc/numeric>` 实验接口](../../../../../../guide/experimental/numeric.md)
