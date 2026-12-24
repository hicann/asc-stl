# `asc::argmin`

## 产品支持情况

昇腾 950PR / 950DT，AIV SIMD。

## 功能说明

输出指定轴上最小值首次出现的下标。使用 indexed_value 输出时同时保留值。

头文件 `<asc/numeric>`。实验接口要求将 `experimental/include` 放在 `include` 之前。

## 声明

```cpp
template <class T, class Input, class Output>
__aicore__ execution_status argmin(Output dst, Input src, unsigned axis, asc::std::span<asc_stl_lib_simt_ubuf asc::std::byte>) noexcept;
```

## 参数说明

| 参数 | 含义 |
| --- | --- |
| `dst` | 接收结果的视图或参与累加的目标。 |
| `src` | 提供输入元素的寄存器或视图。 |
| `axis` | 从零起算的轴编号。 |
| `workspace` | 原型末尾未命名的 UB 字节视图。 |

## 返回值说明

UB 重载返回 `execution_status`。`success()` 为真时可使用结果，失败时通过 `code()` 判断原因。轴号越界、目标维数不为 1 或目标长度与归约后的长度不符时返回 `invalid_argument`。轴号和目标维数有效，但输入维数超过 2 时返回 `unsupported`。失败时不改写输出。需要写出结果但归约轴长度为 0 时，也返回 `invalid_argument`。

## 约束说明

归约的目标是一维视图，扫描的输出与输入同形。`argmin`、`argmax` 可以写出下标或包含值和下标的 `indexed_value<T>`，并列时取首次出现的位置。

当需要写出结果时，整型下标必须能表示归约轴上的所有位置。例如，`uint8_t` 可以表示长度为 256 的轴上从 0 到 255 的下标。轴长达到 257 时，函数返回 `invalid_argument`，保留原输出，即使极值在第一个位置也如此。

一维归约仅接受 `axis=0`，`dst` 必须是一维且长度为 1。对 `M×N` 输入，`axis=0` 固定列、遍历行，输出长度为 `N`；`axis=1` 固定行、遍历列，输出长度为 `M`。目标形状或轴不合法时返回 `invalid_argument`。`argmin/argmax` 的索引从每条线的 0 开始，例：按行对 `[[8,3],[2,9]]` 取最大值下标，得到 `[0,1]`。

## 调用示例

对一行特征 [3,1,4,2] 进行规约，结果为 1。

在 AIV 控制侧处理一个已经搬入 UB 的 tile。

```cpp
#include <asc/numeric>

#if defined(__NPU_ARCH__)
__aicore__ inline asc::execution_status process_tile(__ubuf__ unsigned* output,
    __ubuf__ const float* samples,
    unsigned n)
{
    auto dst = asc::std::span(output, 1u);
    auto src = asc::std::span(samples, n);
    return asc::argmin<float>(dst, src, 0, {});
}
#endif
```

## 关联 API

- [头文件声明](../../../../../../../../experimental/include/asc/__numeric/axis_reduce.h)
- [`<asc/numeric>` 实验接口](../../../../../../guide/experimental/numeric.md)
