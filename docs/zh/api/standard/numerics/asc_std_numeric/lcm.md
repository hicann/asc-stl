# asc::std::lcm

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

`asc::std::lcm`计算两个整数的最小公倍数。

标准语义参考：[cppreference `numeric`](https://en.cppreference.com/w/cpp/header/numeric)。

## 函数原型

```cpp
namespace asc::std {
template<class T, class U> constexpr common_type_t<T, U> lcm(T left, U right);
} // namespace asc::std
```

## 参数说明

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `T` | 左操作数的整数类型；不含bool。 |
| `U` | 右操作数的整数类型；不含bool。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `left` | 输入 | 求最小公倍数的左整数操作数。 |
| `right` | 输入 | 求最小公倍数的右整数操作数。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `common_type_t<T, U>` | 返回两个整数的最小公倍数的计算结果。 |

## 约束说明

- 模板参数`T`、`U`须为整型且非`bool`，否则触发编译期断言。
- 两参数的绝对值与最小公倍数结果均须能由公共结果类型`common_type_t<T, U>`表示，违反该先决条件时结果不受保证。

## 调用示例

单核调用时，`out` 至少容纳 5 个 `int`。两个 int 的最小正公倍数为 12。任一参数为零时返回 0。选择输入时，应保证绝对值和结果能由公共整数类型表示。int 与 unsigned int 的公共结果类型为 unsigned int；9 与 6 的最小公倍数是 18。另验证相同正数返回自身、双零返回零。预期依次写入 `[12, 0, 18, 13, 0]`。

```cpp
#include <asc/std/numeric>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_lcm(__gm__ int* out)
{
    out[0] = s::lcm(-6, 4);
    out[1] = s::lcm(0, 4);
    out[2] = static_cast<int>(s::lcm(-9, 6U));
    out[3] = s::lcm(13, 13);
    out[4] = s::lcm(0, 0);
}
```

## 关联API

- [本头文件的接口列表](asc_std_numeric.md)
