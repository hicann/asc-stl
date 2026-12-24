# `asc::inclusive_scan`

## 产品支持情况

昇腾 950PR / 950DT，AIV SIMD。

## 功能说明

沿指定轴求前缀和，每个输出包含当前位置的输入。

头文件 `<asc/numeric>`。实验接口要求将 `experimental/include` 放在 `include` 之前。

## 声明

```cpp
template <class Output, class Input>
__aicore__ execution_status inclusive_scan(Output dst, Input src, unsigned axis, asc::std::span<asc_stl_lib_simt_ubuf asc::std::byte>) noexcept;
```

## 参数说明

| 参数 | 含义 |
| --- | --- |
| `dst` | 接收结果的视图或参与累加的目标。 |
| `src` | 提供输入元素的寄存器或视图。 |
| `axis` | 从零起算的轴编号。 |
| `workspace` | 原型末尾未命名的 UB 字节视图。 |

## 返回值说明

UB 重载返回 `execution_status`。`success()` 为真时可使用结果，失败时通过 `code()` 判断原因。输入输出维数不同，或在一维、二维视图上指定了无效的轴或不一致的形状，返回 `invalid_argument`。输入输出维数相同但超出一维、二维范围时返回 `unsupported`。失败时不改写输出。

## 约束说明

`inclusive_scan` 用 `dst` 的元素类型逐项累加并包含当前位置。例如，沿一维输入 `[2,3,4]` 扫描得到 `[2,5,9]`。

## 调用示例

把每行的计数转换为累计结束位置。[2,3,4] 对应 [2,5,9]。

在 AIV 控制侧处理一个已经搬入 UB 的 tile。

```cpp
#include <asc/numeric>

#if defined(__NPU_ARCH__)
__aicore__ inline asc::execution_status process_tile(__ubuf__ float* output,
    __ubuf__ const float* samples,
    unsigned n)
{
    auto dst = asc::std::span(output, n);
    auto src = asc::std::span(samples, n);
    return asc::inclusive_scan(dst, src, 0, {});
}
#endif
```

## 关联 API

- [头文件声明](../../../../../../../../experimental/include/asc/__numeric/scan.h)
- [`<asc/numeric>` 实验接口](../../../../../../guide/experimental/numeric.md)
