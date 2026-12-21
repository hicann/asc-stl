# asc::round_down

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

返回不大于 value 的最大整倍数，计算为 value 减去余数。value 须非负，multiple 须为正。

通过实验入口使用：将 `experimental/include` 放在 `include` 之前。

## 函数原型

```cpp
template<class T> constexpr T round_down(T value, T multiple) noexcept;
```

## 参数说明

| 参数 | 说明 |
| --- | --- |
| `T` | `T` 为 `signed char`、`short`、`int`、`long`、`long long` 或其对应的无符号类型。 |
| `value` | 待对齐的非负整数。 |
| `multiple` | 正的对齐单位，与 `value` 同型。 |

## 返回值说明

返回 `T` 类型的 `value - value % multiple`。

## 约束说明

Host、950 设备标量代码可用。T 为受支持的标准整数类型，不含 bool。

## 调用示例

```cpp
#include <asc/cmath>

constexpr bool verify_example()
{
    return asc::round_down(17, 6) == 12;
}
```

## 关联API

- [本头文件的接口列表](asc_cmath.md)
- [使用指南](../../../../guide/experimental/cmath.md)
