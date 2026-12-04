# asc::std::numbers::inv_sqrtpi_v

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

头文件路径为：`<asc/std/numbers>`。

`asc::std::numbers::inv_sqrtpi_v` 表示圆周率平方根的倒数 1/√π。以 `float` 实例化后的值约为 0.564189613。

标准语义参考：[cppreference `numbers`](https://en.cppreference.com/w/cpp/header/numbers)。

## 声明

```cpp
namespace asc::std::numbers {
template<class Tp> inline constexpr Tp inv_sqrtpi_v = __numbers<Tp>::__inv_sqrtpi();
}
```

## 约束说明

- C++17 和 C++20 均支持。`Tp` 是类型模板参数，当前实现仅提供 `float`；实例化 `int`、`double` 或 `long double` 会触发编译期断言。
- 同名模板有两种限定写法，`asc::std::inv_sqrtpi_v<float>` 和 `asc::std::numbers::inv_sqrtpi_v<float>` 使用相同的单精度值。读取独立的双精度命名对象请使用 `asc::std::numbers::inv_sqrtpi`。

## 调用示例

`out` 指向能容纳 4 个 `int` 的全局内存。圆周率平方根的倒数约为 0.5641896。两倍的值约为 1.128。两个数分别乘以 1000，再转成 int 舍去小数部分。`out[2]` 把这个 `float` 的 32 个二进制位按整数读出，结果是 `0x3f106ebb`。`out[3]` 比较两种写法，值相等时写入 1。预期写入 `[564, 1128, 1058041531, 1]`。

```cpp
#include <asc/std/numbers>
#include <asc/std/type_traits>
#include <asc/std/bit>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_numbers_numbers_inv_sqrtpi_v(__gm__ int* out)
{
    static_assert(s::is_same_v<decltype(s::numbers::inv_sqrtpi_v<float>), const float>);
    constexpr float value = s::numbers::inv_sqrtpi_v<float>;
    constexpr float result = 2 * value;
    out[0] = static_cast<int>(1000 * value);
    out[1] = static_cast<int>(1000 * result);
    const unsigned binary32_bits = s::bit_cast<unsigned>(value);
    out[2] = static_cast<int>(binary32_bits);
    out[3] = s::inv_sqrtpi_v<float> == s::numbers::inv_sqrtpi_v<float>;
}
```

## 关联API

- [本头文件的接口列表](asc_std_numbers.md)
