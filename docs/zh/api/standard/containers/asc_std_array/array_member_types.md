# asc::std::array — `value_type`, `size_type`, `difference_type`, `reference`, `const_reference`, `pointer`, `const_pointer`, `iterator`, `const_iterator`, `reverse_iterator`, `const_reverse_iterator`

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

普通数组和零长度数组都有这 11 个类型别名。size_type 表示元素个数，difference_type 表示同一非空数组中两个迭代器之间的有符号距离。可写迭代器是指向 T 的指针，只读迭代器给 T 加上 const。两种反向迭代器分别包装对应的正向指针。

## 声明

```cpp
using value_type = T;
using size_type = size_t;
using difference_type = ptrdiff_t;
using reference = T&;
using const_reference = const T&;
using pointer = T*;
using const_pointer = const T*;
using iterator = pointer;
using const_iterator = const_pointer;
using reverse_iterator = asc::std::reverse_iterator<iterator>;
using const_reverse_iterator = asc::std::reverse_iterator<const_iterator>;
```

## 约束说明

空数组同样可以使用上述类型名，但没有可供解引用的元素。

## 调用示例

### SIMD 编程

两个输入平面各有两块，按平面连续存放。把块交错写出。value_type 用于表中保存的源块编号，size_type 用于输出块下标，const_iterator 保证只读访问，输出块次序为 0、2、1、3。

每块有 8 个相邻的 `unsigned`。启动 4 个核，输入输出均为独立的 32 字节对齐缓冲区，各容纳 32 个元素。

```cpp
#include <asc/std/array>
#include "c_api/asc_simd.h"

__global__ __vector__ void interleave_tile_banks(__gm__ unsigned* input, __gm__ unsigned* output)
{
    asc_init();
    constexpr unsigned tile_size = 8;
    const unsigned tile = block_idx;
    using Map = asc::std::array<unsigned, 4>;
    const Map order{{0, 2, 1, 3}};
    const Map::size_type index = tile;
    const Map::const_iterator first = order.cbegin();
    const Map::value_type source = first[index];
    __ubuf__ unsigned local[tile_size];
    asc_copy_gm2ub(local, input + source * tile_size, sizeof(local));
    asc_sync_notify(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + tile * tile_size, local, sizeof(local));
    asc_sync();
}
```

### SIMT 编程

每个线程求一个 RGB 像素的最大通道值。局部变量和输入范围都使用 Pixel 的元素与迭代器类型，const_reference 在遍历时只读引用原通道。输入 (5, 1, 9)、(2, 8, 6) 得到 [9, 8]。

按一维网格启动至少 `count` 个线程，输入和输出使用独立缓冲区。

```cpp
#include <asc/std/array>

__global__ void pixel_peak(const unsigned* input, unsigned* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    using Pixel = asc::std::array<unsigned, 3>;
    const unsigned* p = input + 3 * i;
    const Pixel pixel{{p[0], p[1], p[2]}};
    Pixel::value_type peak = pixel.front();
    for (Pixel::const_iterator it = pixel.cbegin(); it != pixel.cend(); ++it) {
        Pixel::const_reference channel = *it;
        if (peak < channel) {
            peak = channel;
        }
    }
    output[i] = peak;
}
```

## 关联API

- [本头文件的接口列表](asc_std_array.md)
