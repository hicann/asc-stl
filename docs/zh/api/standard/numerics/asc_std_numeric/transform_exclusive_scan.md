# asc::std::transform_exclusive_scan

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

先写出初值。之后的每一项都由之前各元素经 `u` 变换后的值与初值通过 `b` 依次合并得到。当前元素的变换结果从下一项输出起才计入。

本页说明顺序执行的重载。Device并行提交入口为[`asc::parallel::transform_exclusive_scan`](../../../extension/device_parallel_algorithms_and_arguments/asc_algorithm/parallel_transform_exclusive_scan.md)，其参数、状态返回和完成条件见对应页面。

标准语义参考：[cppreference `numeric`](https://en.cppreference.com/w/cpp/header/numeric)。

## 函数原型

### 原型1

```cpp
namespace asc::std {
template<class InputIterator, class OutputIterator, class T, class BinaryO, class UnaryO> constexpr OutputIterator transform_exclusive_scan(InputIterator first, InputIterator last, OutputIterator result, T init, BinaryO b, UnaryO u);
} // namespace asc::std
```

该原型适用于`C++17+`，可用位置为Host、AI Core SIMD编程、AI Core SIMT编程。

## 参数说明

### 原型1的参数

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `InputIterator` | 可解引用读取元素、可递增到下一元素的迭代器类型，例如 `const int*`。 |
| `OutputIterator` | 可写入结果并递增的迭代器类型，例如指向输出数组的 `int*`。 |
| `T` | 归约初值与前缀结果的类型。 |
| `BinaryO` | 前缀归约的二元运算可调用对象类型：接受当前累加值与变换后的元素。 |
| `UnaryO` | 一元变换可调用对象类型：对每个输入元素先变换再归约。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `first` | 输入 | 输入范围的起始迭代器或指针。 |
| `last` | 输入 | 输入范围的结束位置，不包含该位置。 |
| `result` | 输出 | 输出范围的起点。每个输入元素写出一个结果，调用方需预留相应数量的位置。 |
| `init` | 输入 | 前缀归约的初始累加值；作为输出范围首个元素，不并入当前项的变换结果。 |
| `b` | 输入 | 二元归约运算对象，把`u`变换后的当前元素并入累加值。 |
| `u` | 输入 | 一元变换运算对象，先作用于每个输入元素，再参与归约。 |

## 返回值说明

| 适用原型 | 返回值类型 | 含义 |
| --- | --- | --- |
| 原型1 | `OutputIterator` | 返回输出范围中最后一个写入结果之后的位置。 |

## 约束说明

- `[first, last)`须为有效的可读输入范围；从`result`起须能写入相同数量的结果。
- 先调用一元操作变换输入，再调用二元操作归约；非空范围首个输出为`init`，各输出不包含当前位置的变换结果。
- 归约结果须可赋回`T`；运算不得修改输入范围或使迭代器失效。允许`result == first`的原地计算。

## 调用示例

单核调用时，`out` 至少容纳 6 个 `int`。输入是三个 int，result 有三个可写位置。每组输出先记录返回指针前进的元素数 3，再记录三个结果。每个输入先取负。当前位置收到加入该输入前的和，所以输出以 10 开头，最后一项为 10−2−3。仅有一项且原地扫描时只写初值 7，因为该项不包含在自己的输出中。空区间则不写任何元素。预期依次写入 `[3, 10, 8, 5, 7, 1]`。

```cpp
#include <asc/std/numeric>
#include <asc/std/functional>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_transform_exclusive_scan(__gm__ int* out)
{
    int data[] = {2, 3, 4};
    int result[3] = {};
    int* end = s::transform_exclusive_scan(data, data + 3, result, 10, s::plus<int>{}, s::negate<int>{});
    out[0] = end - result;
    out[1] = result[0];
    out[2] = result[1];
    out[3] = result[2];
    int single[] = {-4};
    s::transform_exclusive_scan(single, single + 1, single, 7, s::plus<int>{}, s::negate<int>{});
    out[4] = single[0];
    out[5] = s::transform_exclusive_scan(single, single, single, 7, s::plus<int>{}, s::negate<int>{}) == single;
}
```

## 关联API

- [`asc::device_policy`](../../../runtime/execution_policies_and_status/asc_execution_policy_h/device_policy.md)：指定Stream、临时存储和执行要求的Device执行策略。
