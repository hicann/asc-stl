# asc::ceil_integer_log10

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

返回正整数十进制对数的上整。x 大于 1 时对 x−1 取下整后加 1，否则返回 0。

通过实验入口使用：将 `experimental/include` 放在 `include` 之前。

## 函数原型

```cpp
template<class T> constexpr unsigned ceil_integer_log10(T x) noexcept;
```

## 参数说明

| 参数 | 说明 |
| --- | --- |
| `T` | `T` 为 `signed char`、`short`、`int`、`long`、`long long` 或其对应的无符号类型。 |
| `x` | 输入正整数。例如 `x = 100` 时结果为 2。 |

## 返回值说明

返回十进制对数向上取整的 `unsigned` 值。

## 约束说明

Host、950 设备标量代码可用。T 为受支持的标准整数类型，不含 bool。

`x` 须大于 0。非法常量表达式在编译期拒绝，运行期检查由 `asc_stl_lib_enable_assertions` 控制。

## 调用示例

```cpp
#include <asc/cmath>

constexpr bool verify_example()
{
    return asc::ceil_integer_log10(100) == 2 && asc::ceil_integer_log10(101) == 3;
}
```

## 关联API

- [本头文件的接口列表](asc_cmath.md)
- [使用指南](../../../../guide/experimental/cmath.md)
