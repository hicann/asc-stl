# asc::std::saturating_add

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

头文件路径为：`<asc/std/numeric>`。

`asc::std::saturating_add`计算两个同类型整数的和，超出`T`的表示范围时返回相应边界值。

标准语义参考：[cppreference `numeric`](https://en.cppreference.com/w/cpp/header/numeric)。

## 函数原型

```cpp
namespace asc::std {
template<class T> constexpr T saturating_add(T left, T right) noexcept;
} // namespace asc::std
```

## 参数说明

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `T` | 参与饱和加法的整数类型。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `left` | 输入 | 饱和加法的左整数操作数。 |
| `right` | 输入 | 饱和加法的右整数操作数。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `T` | 返回按目标类型边界钳位后的整数结果。 |

## 约束说明

- 标准整数类型可使用`signed char`、`unsigned char`、`short`、`unsigned short`、`int`、`unsigned int`、`long`、`unsigned long`、`long long`和`unsigned long long`；不接受`bool`、普通`char`、`wchar_t`、`char8_t`、`char16_t`、`char32_t`及浮点类型。
- 未显式指定模板实参时，两个输入必须推导出相同的`T`，不进行算术运算通常采用的整型提升。
- 可在Host、AI Core SIMD编程和AI Core SIMT编程中调用；接口为`constexpr`且不抛出异常。

## 调用示例

单核调用时，`out` 至少容纳 5 个 `int`。8 位无符号加法超过 255 时取 255。另以 signed char 同时覆盖下溢、恰好达到上限、超过上限三种情况，数学结果 −140、127、128 分别保存为 −128、127、127。预期依次写入 `[255, 32, -128, 127, 127]`。

```cpp
#include <asc/std/numeric>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_saturating_add(__gm__ int* out)
{
    out[0] = s::saturating_add<unsigned char>(250, 12);
    out[1] = s::saturating_add<unsigned char>(20, 12);
    out[2] = s::saturating_add<signed char>(-120, -20);
    out[3] = s::saturating_add<signed char>(120, 7);
    out[4] = s::saturating_add<signed char>(120, 8);
}
```

## 关联API

- [本头文件的接口列表](asc_std_numeric.md)
