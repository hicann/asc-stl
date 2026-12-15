# `asc::indexed_value`

## 产品支持情况

C++17 / C++20。

## 功能说明

将规约选出的值和它在规约轴上的下标保存在一起。

头文件 `<asc/numeric>`。实验接口要求将 `experimental/include` 放在 `include` 之前。

## 声明

```cpp
template <class T>
struct indexed_value { T value; asc::std::size_t index; };
```

## 约束说明

归约的目标是一维视图，扫描的输出与输入同形。`argmin`、`argmax` 可以写出下标或包含值和下标的 `indexed_value<T>`，并列时取首次出现的位置。

## 调用示例

在 AIV 控制侧处理一个已经搬入 UB 的 tile。

```cpp
#include <asc/numeric>

#if defined(__NPU_ARCH__)
__aicore__ inline asc::execution_status process_tile(__ubuf__ asc::indexed_value<float>* output,
    __ubuf__ const float* samples,
    unsigned n)
{
    auto dst = asc::std::span(output, 1u);
    auto src = asc::std::span(samples, n);
    return asc::argmax<float>(dst, src, 0, {});
}
#endif
```

## 关联 API

- [头文件声明](../../../../../../../../experimental/include/asc/__numeric/indexed_value.h)
- [`<asc/numeric>` 实验接口](../../../../../../guide/experimental/numeric.md)

## 成员

- [`value`](indexed_value_value.md)
- [`index`](indexed_value_index.md)
