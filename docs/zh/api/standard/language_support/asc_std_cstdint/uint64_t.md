# asc::std::uint64_t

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

头文件路径为：`<asc/std/cstdint>`。

`asc::std::uint64_t`是恰好 64 位的无符号整数，可表示从 `0` 到 `18446744073709551615` 的值。

标准语义参考：[cppreference `cstdint`](https://en.cppreference.com/w/cpp/header/cstdint)。

## 声明

该类型由平台stdint.h导入，保持其宽度和符号属性。

```cpp
namespace asc::std {
using ::uint64_t;
}
```

## 约束说明

此别名要求平台提供恰好 64 位的整数类型。选用最小宽度类型 `uint_least64_t` 时，实际宽度可以更大。

## 调用示例

`out` 指向能容纳 3 个 `int` 的全局内存。uint64_t 是恰好 64 位的无符号整数类型。sizeof 计字节，乘以每字节位数 CHAR_BIT 得到位宽。下限为 0。最大值加 1 后显式转回该宽度，结果回到 0。预期写入 `[64, 1, 1]`。

```cpp
#include <asc/std/cstdint>
#include <asc/std/climits>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_cstdint_uint64_t(__gm__ int* out)
{
    using T = s::uint64_t;
    constexpr T low = 0;
    constexpr T high = UINT64_MAX;
    out[0] = sizeof(T) * CHAR_BIT;
    out[1] = low == 0;
    out[2] = static_cast<T>(high + 1u) == 0;
}
```

## 关联API

- [本头文件的接口列表](asc_std_cstdint.md)
