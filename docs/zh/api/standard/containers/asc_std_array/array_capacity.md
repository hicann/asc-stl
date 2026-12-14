# asc::std::array — `empty`, `size`, `max_size`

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

三个查询都由模板实参 Size 决定。size 和 max_size 均返回 size_type 类型的 Size，即使调用者尚未给元素逐一赋值。只有当 Size 为 0 时，empty 才返回 true。

## 声明

```cpp
constexpr bool empty() const noexcept;
constexpr size_type size() const noexcept;
constexpr size_type max_size() const noexcept;
```

## 约束说明

当 Size > 0 时，最大有效下标是 size() - 1。Size 为 0 时没有有效下标。

## 调用示例

### SIMD 编程

把两个输入通道各复制两次。四个核分别负责输出 A、A、B、B；映射表的 empty() 表示是否配置了通道，size() 给出映射长度。本例 max_size() 在编译期保证表长为 2。

每个块有 8 个连续的 `unsigned`。输入和输出是独立的 32 字节对齐缓冲区，每个输出块启动一个核。搬入完成后才由 MTE3 写回该块。

```cpp
#include <asc/std/array>
#include "c_api/asc_simd.h"

__global__ __vector__ void repeat_channels(__gm__ unsigned* input, __gm__ unsigned* output)
{
    asc_init();
    constexpr unsigned tile_size = 8;
    const unsigned tile = block_idx;
    constexpr asc::std::array<unsigned, 2> channels{{0, 1}};
    static_assert(channels.max_size() == 2);
    if (channels.empty() || tile / 2 >= channels.size()) {
        return;
    }
    const unsigned source = channels[tile / 2];
    __ubuf__ unsigned local[tile_size];
    asc_copy_gm2ub(local, input + source * tile_size, sizeof(local));
    asc_sync_notify(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + tile * tile_size, local, sizeof(local));
    asc_sync();
}
```

### SIMT 编程

每个线程读取一个 RGB 像素并计算三通道的整数均值。size() 同时确定输入步长和均值的除数。两个像素 (2, 4, 6)、(5, 8, 11) 得到 [4, 8]。通道值取 0 到 255。

按一维网格启动至少 `count` 个线程，输入和输出使用独立缓冲区。

```cpp
#include <asc/std/array>

__global__ void mean_rgb(const unsigned* input, unsigned* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    asc::std::array<unsigned, 3> rgb{};
    unsigned sum = 0;
    for (unsigned c = 0; c < rgb.size(); ++c) {
        rgb[c] = input[i * rgb.size() + c];
        sum += rgb[c];
    }
    output[i] = sum / rgb.size();
}
```

## 关联API

- [本头文件的接口列表](asc_std_array.md)
