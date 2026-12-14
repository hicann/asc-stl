# asc::std::layout_stride::mapping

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

`layout_stride::mapping<Extents>`按调用方提供的各维步长把多维索引映射到线性存储偏移。

标准语义参考：[cppreference `mdspan`](https://en.cppreference.com/w/cpp/header/mdspan)。

## 声明

所属类型：[`asc::std::layout_stride`](layout_stride.md)。

```cpp
// asc::std::layout_stride 类内的声明节选；模板形参和其他成员由所属类提供。
template<class Extents> class mapping;
```

## 约束说明

- Host、AI Core SIMD编程 和AI Core SIMT编程兼容plain pointer域。

## 调用示例

每个线程处理一个分块。每个输入给出分块高度，宽为 3。计算逻辑坐标 (1,1) 的物理元素偏移。两行之间跨 4 个元素。 输入 [2,3] 时输出 [5, 5]。

```cpp
#include <asc/std/mdspan>
#include <asc/std/cstddef>
#include <asc/std/array>
#include <asc/std/utility>

__global__ void tensor_layout_stride_mapping(const int* input, int* output, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    using Shape = asc::std::extents<int, asc::std::dynamic_extent, 3>;
    using Mapping = asc::std::layout_stride::mapping<Shape>;
    const Shape shape(input[row]);
    const asc::std::array<int, 2> strides{{4, 1}};
    const Mapping mapping(shape, strides);
    output[row] = mapping(1, 1);
}
```

## 关联API

- [`asc::std::layout_stride`](layout_stride.md)
- [本头文件的接口列表](asc_std_mdspan.md)
