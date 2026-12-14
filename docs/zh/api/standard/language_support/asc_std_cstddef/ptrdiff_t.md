# asc::std::ptrdiff_t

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

`asc::std::ptrdiff_t` 同一数组中的两个指针相减时使用的带符号整数结果类型。

标准语义参考：[cppreference `cstddef`](https://en.cppreference.com/w/cpp/header/cstddef)。

## 声明

```cpp
namespace asc::std {
using ::ptrdiff_t;
} // namespace asc::std
```

## 约束说明

指针可指向数组元素或尾后位置。相减结果按元素计数，并且必须能以 ptrdiff_t 表示。

## 调用示例

### SIMT 编程：计算局部峰值相对中心的位置

输入的每行含三个整数采样点，一个线程处理一行。找出第一个最大值后，以两个指针相减得到它相对中间采样点的元素距离。左移一格得到 −1，右移一格得到 1。输入三行 `[8, 4, 3]`、`[1, 2, 5]`、`[1, 9, 3]`，输出 `[-1, 1, 0]`。

按一维网格启动至少 `count` 个线程。输入有 `3 × count` 个元素，输出有 `count` 个元素，两者使用独立缓冲区。

```cpp
#include <asc/std/cstddef>

__global__ void peak_displacement(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int* row = input + 3 * i;
    const int* peak = row;
    for (unsigned col = 1; col < 3; ++col) {
        if (row[col] > *peak) {
            peak = row + col;
        }
    }
    const asc::std::ptrdiff_t displacement = peak - (row + 1);
    output[i] = static_cast<int>(displacement);
}
```

## 关联API

- [本头文件的接口列表](asc_std_cstddef.md)
