# asc::std::numbers::inv_sqrt3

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

`asc::std::numbers::inv_sqrt3` 表示3 的正平方根的倒数 1/√3。这是声明为 `inline constexpr double` 的命名对象，其 binary64 值约为 0.57735026918962573。

标准语义参考：[cppreference `numbers`](https://en.cppreference.com/w/cpp/header/numbers)。

## 声明

```cpp
namespace asc::std::numbers {
inline constexpr double inv_sqrt3 = 0x1.279a74590331c4d218f81e4afb25p-1;
}
```

## 约束说明

- C++17 和 C++20 均提供该对象，无模板实参或函数参数。该常量直接按双精度舍入；把同名的 `inv_sqrt3_v<float>` 转成 double 只能保留单精度近似值。
- Kernel 可在编译期读取命名常量并写出整数结果。950 的 BiSheng 编译器会拒绝在 AI Core 函数中用 GM 读入的 double 值执行乘法；该限制同样适用于 SIMT 编译。

## 调用示例

`out` 指向能容纳 4 个 `int` 的全局内存。3 的平方根的倒数约为 0.57735026918962573。将三个相同的分量相加得到约 1.732。两个数分别乘以 1000，再转成 int 舍去小数部分。`out[2]` 为 1，因为常量的值等于双精度字面量 `0x1.279a74590331cp-1`。将单精度值转换为 `double` 时，先前舍入的精度无法恢复，因此 `out[3]` 为 0。预期写入 `[577, 1732, 1, 0]`。

```cpp
#include <asc/std/numbers>
#include <asc/std/type_traits>

namespace s = asc::std;

namespace {
static_assert(s::is_same_v<decltype(s::numbers::inv_sqrt3), const double>);
constexpr double value = s::numbers::inv_sqrt3;
constexpr double result = 3 * value;
constexpr bool exact_binary64 = value == 0x1.279a74590331cp-1;
constexpr bool equals_widened_float = value == static_cast<double>(s::inv_sqrt3_v<float>);
constexpr int scaled_value = static_cast<int>(1000 * value);
constexpr int scaled_result = static_cast<int>(1000 * result);
}

extern "C" __global__ __vector__ void example_numbers_numbers_inv_sqrt3(__gm__ int* out)
{
    out[0] = scaled_value;
    out[1] = scaled_result;
    out[2] = exact_binary64;
    out[3] = equals_widened_float;
}
```

## 关联API

- [本头文件的接口列表](asc_std_numbers.md)
