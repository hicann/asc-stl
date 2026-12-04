# asc::std::imaxdiv_t

## 产品支持情况

<!-- npu="950" id1 -->
- Ascend 950PR&950DT系列产品：支持
<!-- end id1 -->
<!-- npu="A3" id2 -->
- Atlas A3系列产品：不支持
<!-- end id2 -->
<!-- npu="910b" id3 -->
- Atlas A2系列产品：不支持
<!-- end id3 -->
<!-- npu="310b" id4 -->
- Atlas 200I/500 A2推理产品：不支持
<!-- end id4 -->
<!-- npu="310p" id5 -->
- Atlas推理系列产品AI Core：不支持
<!-- end id5 -->
<!-- npu="310p" id6 -->
- Atlas推理系列产品Vector Core：不支持
<!-- end id6 -->
<!-- npu="910" id7 -->
- Atlas训练系列产品：不支持
<!-- end id7 -->

## 功能说明

头文件为 `<asc/std/cinttypes>`。

`asc::std::imaxdiv_t` 是 `imaxdiv` 的返回类型。`quot` 保存商，`rem` 保存余数，两个字段均为 `intmax_t`。

## 声明

```cpp
namespace asc::std {
struct imaxdiv_t {
    intmax_t quot;
    intmax_t rem;
};
} // namespace asc::std
```

## 约束说明

quot 保存向零截断的商；rem 保存带符号余数。对可表示的商与非零除数，两者可按 quot × denominator + rem 还原被除数。

## 调用示例

`out` 指向全局内存，可写入 5 个 `int`。quot 与 rem 都是 intmax_t 字段。−17 除以 5 得到商 −3、余数 −2，代回 (−3)×5−2 等于 −17。12 可以被 4 整除，此时商为 3 且 rem 为 0。预期写入 `[-3, -2, 1, 3, 0]`。

```cpp
#include <asc/std/cinttypes>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_cinttypes_imaxdiv_t(__gm__ int* out)
{
    const s::imaxdiv_t parts = s::imaxdiv(s::intmax_t{-17}, s::intmax_t{5});
    const s::imaxdiv_t exact = s::imaxdiv(s::intmax_t{12}, s::intmax_t{4});
    out[0] = static_cast<int>(parts.quot);
    out[1] = static_cast<int>(parts.rem);
    out[2] = parts.quot * 5 + parts.rem == -17;
    out[3] = static_cast<int>(exact.quot);
    out[4] = static_cast<int>(exact.rem);
}
```


## 关联API

- [本头文件的接口列表](asc_std_cinttypes.md)
