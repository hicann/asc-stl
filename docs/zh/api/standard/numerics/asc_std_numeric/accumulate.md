# asc::std::accumulate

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

从 `init` 开始，依次将每个输入元素加到当前值上。传入 `binary_op` 时，用它计算下一步的值。

标准语义参考：[cppreference `numeric`](https://en.cppreference.com/w/cpp/header/numeric)。

## 函数原型

### 原型1

```cpp
namespace asc::std {
template<class InputIterator, class T, class BinaryOperation> [[nodiscard]] constexpr T accumulate(InputIterator first, InputIterator last, T init, BinaryOperation binary_op);
} // namespace asc::std
```

### 原型2

```cpp
namespace asc::std {
template<class InputIterator, class T> [[nodiscard]] constexpr T accumulate(InputIterator first, InputIterator last, T init);
} // namespace asc::std
```

## 参数说明

### 原型1的参数

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `InputIterator` | 可解引用读取元素、可递增到下一元素的迭代器类型，例如 `const int*`。 |
| `T` | 归约初值、中间累加值与返回结果的类型。 |
| `BinaryOperation` | 逐步合并累加值的二元运算可调用对象类型：接受累加值T及输入迭代器解引用所得值并返回可转换为T的结果。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `first` | 输入 | 输入范围的起始迭代器或指针。 |
| `last` | 输入 | 输入范围的结束位置，不包含该位置。 |
| `init` | 输入 | 累加的起始值。输入为空时，函数直接返回此值。 |
| `binary_op` | 输入 | 二元归约运算对象，按binary_op(当前累加值, 当前元素)逐步合并初值与各元素；省略该参数的重载使用`operator+`。 |

### 原型2的参数

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `InputIterator` | 可解引用读取元素、可递增到下一元素的迭代器类型，例如 `const int*`。 |
| `T` | 归约初值、中间累加值与返回结果的类型。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `first` | 输入 | 输入范围的起始迭代器或指针。 |
| `last` | 输入 | 输入范围的结束位置，不包含该位置。 |
| `init` | 输入 | 累加的起始值。输入为空时，函数直接返回此值。 |

## 返回值说明

| 适用原型 | 返回值类型 | 含义 |
| --- | --- | --- |
| 原型1 | `T` | 从 `init` 开始逐项调用 `binary_op` 得到的最终值。 |
| 原型2 | `T` | 初值与所有输入元素的和。 |

## 约束说明

- `[first, last)`须为有效的可读输入范围。
- 默认重载按`init + *first`累加；自定义重载按`binary_op(init, *first)`累加，结果须可赋回`T`。
- 输入按迭代顺序处理；累加对象按移动语义传给运算。运算不得修改输入范围或使迭代器失效。

## 调用示例

单核调用时，`out` 至少容纳 4 个 `int`。按顺序合并三个 int。以 10 为初值相加得到 19，以 1 为初值相乘得到 24。两个指针相等时没有元素可读，直接返回初值 10。另以 short 元素和 long 初值 20 累加，结果类型由初值决定，得到 22。预期依次写入 `[19, 24, 10, 22]`。

```cpp
#include <asc/std/numeric>
#include <asc/std/functional>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_accumulate(__gm__ int* out)
{
    int data[] = {2, 3, 4};
    out[0] = s::accumulate(data, data + 3, 10);
    out[1] = s::accumulate(data, data + 3, 1, s::multiplies<int>{});
    out[2] = s::accumulate(data, data, 10);
    const short samples[] = {-4, 6};
    out[3] = s::accumulate(samples, samples + 2, 20L);
}
```

## 关联API

- [本头文件的接口列表](asc_std_numeric.md)

[完整使用示例](../../../../../../examples/standard/array_statistics/README.md)。
