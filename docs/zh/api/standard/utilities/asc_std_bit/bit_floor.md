# asc::std::bit_floor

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

`asc::std::bit_floor`返回不大于输入的最大2的幂。

标准语义参考：[cppreference `bit`](https://en.cppreference.com/w/cpp/header/bit)。

## 函数原型

```cpp
namespace asc::std {
template<class T> [[nodiscard]] constexpr T bit_floor(T value) noexcept;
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
| `value` | 输入 | 待向下取整到2的幂的无符号整数；返回不大于它的最大2的幂，输入为0时返回0。 |

## 返回值说明

| 返回类型 | 含义 |
| --- | --- |
| `T` | 结果为不超过输入的最大二次幂；输入 0 时返回 0。 |

## 约束说明

可传入 `unsigned char`、`unsigned short`、`unsigned int`、`unsigned long` 或 `unsigned long long`。编译目标启用 128 位整数扩展时也接受 `__uint128_t`。

## 调用示例

由一个 AI Core 将结果写入 `out`，输出缓冲区至少容纳 3 个 `int`。输入显式取 8 位无符号整数。0 返回 0。8 与 15 的结果都是 8，即不超过输入的最大 2 的幂。预期依次写入 `[0, 8, 8]`。

```cpp
#include <asc/std/bit>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_bit_floor(__gm__ int* out)
{
    out[0] = s::bit_floor(static_cast<unsigned char>(0));
    out[1] = s::bit_floor(static_cast<unsigned char>(8));
    out[2] = s::bit_floor(static_cast<unsigned char>(15));
}
```

## 关联API

- [本头文件的接口列表](asc_std_bit.md)
