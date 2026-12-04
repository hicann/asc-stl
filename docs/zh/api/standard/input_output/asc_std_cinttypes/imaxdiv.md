# asc::std::imaxdiv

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

`asc::std::imaxdiv` 将两个 `intmax_t` 整数相除，在一次调用中返回商和余数。

## 函数原型

```cpp
namespace asc::std {
constexpr imaxdiv_t imaxdiv(intmax_t numerator, intmax_t denominator) noexcept;
}  // namespace asc::std
```

## 参数说明

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `numerator` | 输入 | `intmax_t` 类型的被除数。 |
| `denominator` | 输入 | `intmax_t` 类型的除数。传入 0 时，本实现按 1 计算。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `imaxdiv_t` | `quot` 为向零截断的商。`rem` 为余数，当其非零时与被除数同号。 |

## 约束说明

必须排除最小 intmax_t 除以 −1，该商无法表示。对零除数，本实现使用 1 代替并返回 {numerator, 0}；按标准 C 语义编写的可移植代码应先排除零除数。

## 调用示例

`out` 指向全局内存，可写入 6 个 `int`。两个参数都是 intmax_t。−17÷5 与 17÷(−5) 的商都向零截成 −3，余数分别为 −2 和 2。本实现将零除数替换成 1，所以 (7, 0) 返回商 7、余数 0。这是 ASC-STL 对零除数的处理。预期写入 `[-3, -2, -3, 2, 7, 0]`。

```cpp
#include <asc/std/cinttypes>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_cinttypes_imaxdiv(__gm__ int* out)
{
    using T = s::intmax_t;
    const auto negative = s::imaxdiv(T{-17}, T{5});
    const auto reversed = s::imaxdiv(T{17}, T{-5});
    const auto guarded = s::imaxdiv(T{7}, T{0});
    out[0] = static_cast<int>(negative.quot);
    out[1] = static_cast<int>(negative.rem);
    out[2] = static_cast<int>(reversed.quot);
    out[3] = static_cast<int>(reversed.rem);
    out[4] = static_cast<int>(guarded.quot);
    out[5] = static_cast<int>(guarded.rem);
}
```


## 关联API

- [本头文件的接口列表](asc_std_cinttypes.md)
