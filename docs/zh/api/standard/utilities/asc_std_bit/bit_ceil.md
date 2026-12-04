# asc::std::bit_ceil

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

头文件路径为：`<asc/std/bit>`。

`asc::std::bit_ceil`返回不小于输入的最小2的幂。

标准语义参考：[cppreference `bit`](https://en.cppreference.com/w/cpp/header/bit)。

## 函数原型

```cpp
namespace asc::std {
template<class T> [[nodiscard]] constexpr T bit_ceil(T value) noexcept;
} // namespace asc::std
```

## 参数说明

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `T` | 无符号整数类型。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入 | 待向上取整到2的幂的无符号整数；返回不小于它的最小2的幂。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `T` | 返回不小于输入的最小2的幂。 |

## 约束说明

可传入 `unsigned char`、`unsigned short`、`unsigned int`、`unsigned long` 或 `unsigned long long`。编译目标启用 128 位整数扩展时也接受 `__uint128_t`。 结果必须能以输入类型表示；例如 8 位 unsigned char 的最大合法输入为 128。

## 调用示例

由一个 AI Core 将结果写入 `out`，输出缓冲区至少容纳 5 个 `int`。输入显式取 8 位无符号整数。向上取到 2 的幂。0 返回 1，恰好为 2 的幂时保留原值，9 取到 16。只传入向上取整后仍可表示的值。对 8 位 unsigned char，127 取到 128，128 本身仍合法；129 的下一个二次幂无法表示。预期依次写入 `[1, 8, 16, 128, 128]`。

```cpp
#include <asc/std/bit>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_bit_ceil(__gm__ int* out)
{
    out[0] = s::bit_ceil(static_cast<unsigned char>(0));
    out[1] = s::bit_ceil(static_cast<unsigned char>(8));
    out[2] = s::bit_ceil(static_cast<unsigned char>(9));
    out[3] = s::bit_ceil(static_cast<unsigned char>(127));
    out[4] = s::bit_ceil(static_cast<unsigned char>(128));
}
```

## 关联API

- [本头文件的接口列表](asc_std_bit.md)
