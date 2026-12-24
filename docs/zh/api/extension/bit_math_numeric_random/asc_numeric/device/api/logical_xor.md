# `asc::logical_xor`

## 产品支持情况

昇腾 950PR / 950DT，AIV SIMD。

## 功能说明

仅有一个输入非零时写入 1，否则写入 0。

头文件 `<asc/numeric>`。实验接口要求将 `experimental/include` 放在 `include` 之前。

## 声明

```cpp
template <class T>
__aicore__ void logical_xor(
    asc::std::span<asc_stl_lib_simt_ubuf asc::std::uint8_t> dst, asc::std::span<asc_stl_lib_simt_ubuf const T> x, asc::std::span<asc_stl_lib_simt_ubuf const T> y, asc::std::span<asc_stl_lib_simt_ubuf asc::std::byte>) noexcept;
```

## 参数说明

| 参数 | 含义 |
| --- | --- |
| `dst` | 接收结果的视图或参与累加的目标。 |
| `x` | 按相同位置配对的操作数。 |
| `y` | 按相同位置配对的操作数。 |
| `workspace` | 原型末尾未命名的 UB 字节视图。 |

## 返回值说明

UB 重载返回 `void`，写入等长输出。定义 `asc_stl_lib_enable_device_assertions` 时，违反先决条件会终止执行。默认关闭检查。

## 约束说明

UB 的输入、输出长度须一致。最后一个字节视图可为空。

## 调用示例

把非零输入视为有效标记，按元素生成 0 或 1 的字节标记供后续筛选。

在 AIV 控制侧处理一个已经搬入 UB 的 tile。

```cpp
#include <asc/numeric>

#if defined(__NPU_ARCH__)
__aicore__ inline void process_tile(__ubuf__ asc::std::uint8_t* output,
    __ubuf__ const float* samples,
    __ubuf__ const float* reference,
    unsigned n)
{
    auto dst = asc::std::span(output, n);
    auto src = asc::std::span(samples, n);
    auto ref = asc::std::span(reference, n);
    asc::logical_xor(dst, src, ref, {});
}
#endif
```

## 关联 API

- [头文件声明](../../../../../../../../experimental/include/asc/__numeric/compare.h)
- [`<asc/numeric>` 实验接口](../../../../../../guide/experimental/numeric.md)
