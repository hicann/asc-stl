# asc::std::span 的成员类型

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

这些类型别名用于描述元素、元素数量、指针及遍历方式，固定长度与动态长度的成员表略有不同。

## 声明

```cpp
using element_type = T;
using value_type = remove_const_t<T>;
using size_type = size_t;
using difference_type = ptrdiff_t;
using pointer = T*;
using reference = T&;
using iterator = pointer;
using reverse_iterator = asc::std::reverse_iterator<iterator>;
```

仅固定长度模板另外声明：

```cpp
using const_pointer = const T*;
using const_reference = const T&;
```

## 约束说明

只读元素使用 `span<const T>`。把视图对象本身声明为 const，仍可通过 `span<int>` 的引用修改底层 int。此实现的 value_type 只移除 const，保留 volatile。

## 调用示例

### SIMD 编程

输入每行有 16 项，前 8 项有效，后 8 项是填充。每核取一行有效数据并写入紧凑输出。辅助函数的形参和返回值使用同一个 View 的 size_type 和 pointer，返回指针因此保留 GM 地址空间。输入 0…31 时，输出 0…7、16…23。

一行启动一个向量核，count 为输出行数。输入、输出使用独立且 32 字节对齐的 GM 缓冲区。

```cpp
#include <asc/std/span>
#include "c_api/asc_simd.h"

template <class View>
CANN_ASC_STL_API typename View::pointer row_start(View rows, typename View::size_type row)
{
    return rows.data() + 16 * row;
}

__global__ __vector__ void pack_strided_rows(__gm__ unsigned* input, __gm__ unsigned* output, unsigned count)
{
    asc_init();
    const auto row = static_cast<asc::std::size_t>(block_idx);
    if (row >= count) {
        return;
    }
    using Input = asc::std::span<__gm__ unsigned>;
    Input rows(input, static_cast<Input::size_type>(count) * 16);
    const auto src = Input(row_start(rows, row), 8);
    __ubuf__ unsigned staging[8];
    asc::std::span<__ubuf__ unsigned, 8> buffer(staging, 8);
    asc_copy_gm2ub(buffer.data(), src.data(), buffer.size_bytes());
    asc_sync_notify(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 8 * row, buffer.data(), buffer.size_bytes());
    asc_sync();
}
```

### SIMT 编程

每线程计算一个 RGB 像素的最大通道值与最小通道值之差。只读 span 的 value_type 可用作局部可写累加变量，iterator 和 reference 用于遍历只读通道。输入 (8, 3, 12)、(5, 5, 5) 输出 [9, 0]。

使用一维网格，线程数至少为 `count`。输入输出缓冲区独立，分别容纳上述各组的全部元素。

```cpp
#include <asc/std/span>

__global__ void range_of_channels(const unsigned* input, unsigned* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    using Pixel = asc::std::span<const unsigned, 3>;
    const Pixel channels(input + 3 * i, 3);
    Pixel::value_type low = channels.front();
    Pixel::value_type high = low;
    for (Pixel::iterator it = channels.begin(); it != channels.end(); ++it) {
        Pixel::reference v = *it;
        low = v < low ? v : low;
        high = v > high ? v : high;
    }
    output[i] = high - low;
}
```

## 关联API

- [asc::std::span](span.md)
- [本头文件的接口列表](asc_std_span.md)
