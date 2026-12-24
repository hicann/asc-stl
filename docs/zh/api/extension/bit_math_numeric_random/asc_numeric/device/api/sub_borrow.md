# `asc::sub_borrow`

## 产品支持情况

昇腾 950PR / 950DT，AIV SIMD。

## 功能说明

逐 lane 计算 a − b − (1 − no_borrow_in)。输入和输出标志为 1 均表示无借位。

头文件 `<asc/numeric>`。实验接口要求将 `experimental/include` 放在 `include` 之前。

## 声明

```cpp
template <class T>
__simd_callee__ vector_value<T> sub_borrow(
    vector_value<T> a, vector_value<T> b, vector_mask no_borrow_in, vector_mask& no_borrow_out, vector_mask active) noexcept;
```

## 参数说明

| 参数 | 含义 |
| --- | --- |
| `a` | 按相同位置配对的操作数。 |
| `b` | 按相同位置配对的操作数。 |
| `no_borrow_in` | 逐 lane 无借位标志，1 表示没有借位。 |
| `no_borrow_out` | 逐 lane 无借位标志，1 表示没有借位。 |
| `active` | 本次参与运算的 lane 掩码，宽度与输入元素一致。 |

## 返回值说明

返回承载结果的向量寄存器。

## 约束说明

**进位与借位。** 两个接口都接收 `uint32_t`。对每个有效位置，`add_carry` 计算 `a+b+input`，溢出 32 位时输出标志为 1。`sub_borrow` 计算 `a-b-(1-no_borrow_in)`。输入和输出都以 1 表示无借位、0 表示有借位。多字长减法的最低字传 1，高一字直接使用低一字的输出。例如 `0x00000001_00000000 - 1` 的低字得到 `0xffffffff`、标志 0，高字算 `1-0-1` 得到 0。

## 调用示例

对多字计数器的低字求差。低字运算从无借位开始，保留输出标志以处理高字。

在 VF 内处理 1 至 64 个连续元素，尾部由 active 掩码控制。

```cpp
#include <asc/numeric>

#if defined(__NPU_ARCH__)
__simd_vf__ inline void process_tile(__ubuf__ unsigned* output,
    __ubuf__ const unsigned* x_tile,
    __ubuf__ const unsigned* y_tile,
    unsigned n)
{
    const auto active = asc::first_n_mask<unsigned>(n);
    const auto x = asc::load_vector(asc::std::span<asc_stl_lib_simt_ubuf const unsigned>(x_tile, n), 0, 1, active);
    const auto y = asc::load_vector(asc::std::span<asc_stl_lib_simt_ubuf const unsigned>(y_tile, n), 0, 1, active);
    const auto no_borrow_in = active;
    asc::vector_mask no_borrow_out;
    const auto result = asc::sub_borrow(x, y, no_borrow_in, no_borrow_out, active);
    asc::store_vector(asc::std::span<asc_stl_lib_simt_ubuf unsigned>(output, n), 0, 1, result, active);
}
#endif
```

## 关联 API

- [头文件声明](../../../../../../../../experimental/include/asc/__numeric/carry.h)
- [`<asc/numeric>` 实验接口](../../../../../../guide/experimental/numeric.md)
