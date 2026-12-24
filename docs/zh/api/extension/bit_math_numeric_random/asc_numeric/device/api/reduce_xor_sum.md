# `asc::reduce_xor_sum`

## 产品支持情况

昇腾 950PR / 950DT，AIV SIMD。

## 功能说明

对两输入逐元素按位异或，将结果之和写入 dst[0]。

头文件 `<asc/numeric>`。实验接口要求将 `experimental/include` 放在 `include` 之前。

## 声明

```cpp
template <class T>
__aicore__ execution_status reduce_xor_sum(
    asc::std::span<asc_stl_lib_simt_ubuf T> dst, asc::std::span<asc_stl_lib_simt_ubuf const T> x, asc::std::span<asc_stl_lib_simt_ubuf const T> y, asc::std::span<asc_stl_lib_simt_ubuf asc::std::byte>) noexcept;
```

## 参数说明

| 参数 | 含义 |
| --- | --- |
| `dst` | 接收结果的视图或参与累加的目标。 |
| `x` | 按相同位置配对的操作数。 |
| `y` | 按相同位置配对的操作数。 |
| `workspace` | 原型末尾未命名的 UB 字节视图。 |

## 返回值说明

UB 重载返回 `execution_status`。`success()` 为真时可使用结果，失败时通过 `code()` 判断原因。`reduce_xor_sum` 将两路输入归约为一个结果，沿用归约接口的状态返回。两路长度不同或 `dst.size() != 1` 时返回 `invalid_argument`，不写入目标。两路均为空且目标长度为 1 时写入零并返回 `success`。

## 约束说明

使用 `T` 累加 `Σ(x[i] ^ y[i])`，结果写入 `dst[0]`。

## 调用示例

比较两组整数字段。[1,3] 与 [0,1] 对应的异或值为 [1,2]，总和为 3。

在 AIV 控制侧处理一个已经搬入 UB 的 tile。

```cpp
#include <asc/numeric>

#if defined(__NPU_ARCH__)
__aicore__ inline asc::execution_status process_tile(__ubuf__ unsigned* output,
    __ubuf__ const unsigned* samples,
    __ubuf__ const unsigned* reference,
    unsigned n)
{
    auto dst = asc::std::span(output, 1u);
    auto src = asc::std::span(samples, n);
    auto ref = asc::std::span(reference, n);
    return asc::reduce_xor_sum(dst, src, ref, {});
}
#endif
```

## 关联 API

- [头文件声明](../../../../../../../../experimental/include/asc/__numeric/statistics.h)
- [`<asc/numeric>` 实验接口](../../../../../../guide/experimental/numeric.md)
