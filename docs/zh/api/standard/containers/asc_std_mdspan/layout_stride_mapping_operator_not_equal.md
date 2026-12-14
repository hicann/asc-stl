# asc::std::layout_stride::mapping::`operator!=`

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

头文件路径为：`<asc/std/mdspan>`。

`asc::std::layout_stride::mapping::operator!=`为相等比较的取反。

标准语义参考：[cppreference `mdspan`](https://en.cppreference.com/w/cpp/header/mdspan)。

## 函数原型

所属类型为`layout_stride`::`mapping`<`Extents`>。以下为隐藏友元的声明摘要，省略仅用于参与选择的实现参数；以运算符语法调用。

### 原型1

```cpp
template<class OtherMapping>
friend constexpr bool operator!=(const mapping& left, const OtherMapping& right) noexcept;
```

### 原型2

```cpp
template<class OtherMapping>
friend constexpr bool operator!=(const OtherMapping& left, const mapping& right) noexcept;
```

## 参数说明

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `OtherMapping` | 另一映射类型；须满足下述布局映射条件。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `left` | 输入 | 左侧布局映射；比较其维度及适用的步长信息。 |
| `right` | 输入 | 右侧布局映射；不读取底层元素。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `bool` | 两映射不等时返回`true`。 |

## 约束说明

- `OtherMapping`须符合布局映射要求、秩相同且`is_always_strided()`为true。交换方向的显式形式仅在C++17提供，且`OtherMapping`不能为`layout_stride`自身映射。
- 上述显式不等函数仅在C++17提供；C++20由相等运算符重写不等调用。
- 比较维度及对应的布局信息，不访问或比较底层元素。

## 调用示例

每个线程处理一个分块。缓存的张量有两行三列。判断新分块高度变化时映射是否必须更新。 输入 [2,1] 时输出 [0, 1]。

```cpp
#include <asc/std/mdspan>
#include <asc/std/cstddef>
#include <asc/std/array>
#include <asc/std/utility>

__global__ void tensor_layout_stride_mapping_operator_not_equal(const int* input, int* output, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    using Shape = asc::std::extents<int, asc::std::dynamic_extent, 3>;
    using Mapping = asc::std::layout_stride::mapping<Shape>;
    const Shape original(2), incoming(input[row]);
    const asc::std::array<int, 2> pitch{{4, 1}};
    const Mapping first(original, pitch), second(incoming, pitch);
    output[row] = first != second;
}
```

## 关联API

- [本头文件的接口列表](asc_std_mdspan.md)
