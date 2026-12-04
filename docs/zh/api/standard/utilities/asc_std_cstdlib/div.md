# asc::std::div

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

头文件路径为：`<asc/std/cstdlib>`。

`asc::std::div`同时计算整数商和余数并返回对应结果结构。

标准语义参考：[cppreference `cstdlib`](https://en.cppreference.com/w/cpp/header/cstdlib)。

## 函数原型

### 原型1

```cpp
namespace asc::std {
constexpr div_t div(int numerator, int denominator) noexcept;
} // namespace asc::std
```

### 原型2

```cpp
namespace asc::std {
constexpr ldiv_t div(long numerator, long denominator) noexcept;
} // namespace asc::std
```

### 原型3

```cpp
namespace asc::std {
constexpr lldiv_t div(long long numerator, long long denominator) noexcept;
} // namespace asc::std
```

## 参数说明

### 原型1的参数

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `numerator` | 输入 | `int` 类型的被除数。 |
| `denominator` | 输入 | `int` 类型的除数。 |

### 原型2的参数

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `numerator` | 输入 | `long` 类型的被除数。 |
| `denominator` | 输入 | `long` 类型的除数。 |

### 原型3的参数

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `numerator` | 输入 | `long long` 类型的被除数。 |
| `denominator` | 输入 | `long long` 类型的除数。 |

## 返回值说明

| 适用原型 | 返回值类型 | 含义 |
| --- | --- | --- |
| 原型1 | `div_t` | `quot` 保存商，`rem` 保存余数，两者均为 `int`。 |
| 原型2 | `ldiv_t` | `quot` 保存商，`rem` 保存余数，两者均为 `long`。 |
| 原型3 | `lldiv_t` | `quot` 保存商，`rem` 保存余数，两者均为 `long long`。 |

## 约束说明

ASC-STL 将零除数替换为 1，结果为原被除数和余数 0。商必须能用对应的有符号整数类型表示；最小值除以 −1 的商超出该范围。

## 调用示例

`out` 指向全局内存，可写入 8 个 `int`。字面量后缀分别选中 int、long、long long 重载，结果类型也随之改变。quot 是向零取整的商，rem 与非零被除数同号或为零。使用实际参与运算的除数时，被除数等于商乘以除数再加余数。最后两项检查零除数的 ASC-STL 行为，−9 除以替代值 1 得到 −9 和 0。预期写入 `[-2, -1, -2, 1, 2, -1, -9, 0]`。

```cpp
#include <asc/std/cstdlib>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_cstdlib_div(__gm__ int* out)
{
    const s::div_t i = s::div(-7, 3);
    const s::ldiv_t l = s::div(7L, -3L);
    const s::lldiv_t ll = s::div(-7LL, -3LL);
    out[0] = i.quot; out[1] = i.rem;
    out[2] = static_cast<int>(l.quot); out[3] = static_cast<int>(l.rem);
    out[4] = static_cast<int>(ll.quot); out[5] = static_cast<int>(ll.rem);
    const auto zero = s::div(-9, 0);
    out[6] = static_cast<int>(zero.quot);
    out[7] = static_cast<int>(zero.rem);
}
```

## 关联API

- [本头文件的接口列表](asc_std_cstdlib.md)
