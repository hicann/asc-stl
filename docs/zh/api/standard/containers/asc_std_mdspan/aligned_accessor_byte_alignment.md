# asc::std::aligned_accessor::byte_alignment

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

`asc::std::aligned_accessor::byte_alignment`给出访问器要求的数据起始地址对齐字节数。

标准语义参考：[cppreference `mdspan`](https://en.cppreference.com/w/cpp/header/mdspan)。

## 声明

所属类型：[`aligned_accessor<Element, ByteAlignment>`](aligned_accessor.md)。

```cpp
static constexpr size_t byte_alignment = ByteAlignment;
```

## 约束说明

- Host、AI Core SIMD编程 和AI Core SIMT编程兼容plain pointer域。

## 调用示例

每个线程处理一个分块。输入的每行有 4 个 int 特征，提取第 3 个通道写入稀疏特征流。输入首地址按 16 字节对齐，每行跨度也为 16 字节。 输入 [10,20,30,40], [50,60,70,80] 时输出 [30, 70]。

```cpp
#include <asc/std/mdspan>
#include <asc/std/cstddef>

__global__ void tensor_aligned_accessor_byte_alignment(const int* input, int* output, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    using Features = asc::std::aligned_accessor<const int, 16>;
    Features access;
    const int* first = input + 4 * row;
    static_assert(Features::byte_alignment == 4 * sizeof(int));
    output[row] = access.access(first, 2);
}
```

## 关联API

- [`asc::std::aligned_accessor`](aligned_accessor.md)
- [本头文件的接口列表](asc_std_mdspan.md)
