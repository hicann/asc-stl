# asc::std::extents::static_extent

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

`asc::std::extents::static_extent`返回指定维度的编译期静态长度。

标准语义参考：[cppreference `mdspan`](https://en.cppreference.com/w/cpp/header/mdspan)。

## 函数原型

所属类型：[`asc::std::extents`](extents.md)。

```cpp
// asc::std::extents 类内的声明节选；模板形参和其他成员由所属类提供。
static constexpr size_t static_extent(rank_type index) noexcept;
```

## 参数说明

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `index` | 输入 | 待查询静态长度的维度编号，从0起；须小于维度总数（`rank()`），该维为动态维时返回`dynamic_extent`。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `size_t` | 返回指定维度的编译期静态长度。 |

## 约束说明

- Host、AI Core SIMD编程 和AI Core SIMT编程。

## 调用示例

每个线程处理一个分块。每行输入是一块张量的实际高度，宽度为 3。构造形状并计算该块元素数，高度为 0 时跳过。 输入 [2,0,3] 时输出 [6, 0, 9]。

```cpp
#include <asc/std/mdspan>
#include <asc/std/cstddef>

__global__ void tensor_extents_static_extent(const int* input, int* output, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    using Shape = asc::std::extents<int, asc::std::dynamic_extent, 3>;
    const int height = input[row];
    Shape shape(height);
    static_assert(Shape::static_extent(0) == asc::std::dynamic_extent);
    output[row] = shape.extent(0) * Shape::static_extent(1);
}
```

## 关联API

- [`asc::std::extents`](extents.md)
- [本头文件的接口列表](asc_std_mdspan.md)
