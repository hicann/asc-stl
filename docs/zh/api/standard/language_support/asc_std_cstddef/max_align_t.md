# asc::std::max_align_t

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

头文件路径为：`<asc/std/cstddef>`。

`asc::std::max_align_t` 是一种类型，其对齐要求至少和任何标量类型一样严格。

标准语义参考：[cppreference `cstddef`](https://en.cppreference.com/w/cpp/header/cstddef)。

## 声明

```cpp
namespace asc::std {
using ::max_align_t;
} // namespace asc::std
```

## 约束说明

显式使用 alignas 指定更强对齐的类型可能需要单独处理。

## 调用示例

### SIMT 编程：对齐每行工作区中的临时记录

每行工作区以满足 `max_align_t` 对齐的地址起始，先存 `input[i]` 个字节的掩码，随后放置需要普通标量对齐的临时记录。每个线程将掩码长度向上取整，输出记录相对行起点的字节偏移。设 `A = alignof(asc::std::max_align_t)`，长度 0、1、A 的输出依次是 0、A、A。工作区容量须包含对齐填充和记录本身。 在本例的 950PR 设备编译目标上，A 为 8。

按一维网格启动至少 `count` 个线程。输入有 `count` 个元素，输出有 `count` 个元素，两者使用独立缓冲区。

```cpp
#include <asc/std/cstddef>

__global__ void align_row_workspace(const unsigned* input, asc::std::size_t* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    constexpr auto alignment = alignof(asc::std::max_align_t);
    const asc::std::size_t bytes = input[i];
    const auto padding = (alignment - bytes % alignment) % alignment;
    output[i] = bytes + padding;
}
```

## 关联API

- [本头文件的接口列表](asc_std_cstddef.md)
