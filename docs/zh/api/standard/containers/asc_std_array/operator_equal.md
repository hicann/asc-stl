# `asc::std::operator==`（array）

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

头文件路径为：`<asc/std/array>`。

返回两个数组的对应元素是否全部相等。

## 函数原型

命名空间为 `asc::std`。

```cpp
template<class T, size_t Size>
constexpr bool operator==(const array<T, Size>& left, const array<T, Size>& right);
```

## 参数说明

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `left` | 输入 | 比较的左操作数，比较不修改它。 |
| `right` | 输入 | 比较的右操作数，比较不修改它。 |

`T`是元素类型，`Size`是双方相同的元素数量。

## 返回值说明

结果类型为 `bool`。两个空数组相等。

## 约束说明

比较使用元素的 `==` 运算。零长度数组没有需要访问的元素。

## 调用示例

`out` 指向可容纳 4 个 `int` 的全局内存。两个操作数类型与长度须相同。left 与 right 的首项相等；第二项 −1 小于 0，已经决定顺序，第三项 9 和 −8 不改变结果。依次用 == 比较原顺序、反序、相同内容和两个空数组；相等的数组也包括两个空数组。预期写入 `[0, 0, 1, 1]`。

```cpp
#include <asc/std/array>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_array_operator_equal(__gm__ int* out)
{
    const s::array<int, 3> left{{2, -1, 9}}, right{{2, 0, -8}}, copy = left;
    const s::array<int, 0> empty_a{}, empty_b{};
    out[0] = left == right;
    out[1] = right == left;
    out[2] = left == copy;
    out[3] = empty_a == empty_b;
}
```

## 相关比较接口

其他类型的同名比较运算符见 [variant](../../utilities/asc_std_variant/operator_equal.md)、[string_view](../../strings/asc_std_string_view/operator_equal.md)、[optional](../../utilities/asc_std_optional/operator_equal.md)、[pair](../../utilities/asc_std_utility/pair_operator_equal.md)、[scoped_allocator](../../memory_management/asc_std_scoped_allocator/operator_equal.md)、[complex](../../numerics/asc_std_complex/operator_equal.md)、[philox_engine](../../numerics/asc_std_random/philox_engine_operator_equal.md)、[uniform_real_distribution](../../numerics/asc_std_random/uniform_real_distribution_operator_equal.md)、[uniform_real_distribution_param_type](../../numerics/asc_std_random/uniform_real_distribution_param_type_operator_equal.md)。
