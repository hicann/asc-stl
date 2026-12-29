# asc::std::array — `operator[]`, `front`, `back`, `data`, `elements`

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

非空数组的下标从 0 开始，front 和 back 分别引用下标 0 和 Size - 1 的元素。对于可写数组，可通过返回的引用或指针修改可写元素；对于 const 数组，返回的元素类型增加 const。当前实现的非空数组公开用于存储元素的成员 elements。零长度数组的 data() 返回空指针。

## 声明

```cpp
// Size > 0
T elements[Size];

// array<T, Size> and array<T, 0>
constexpr reference operator[](size_type index) noexcept;
constexpr const_reference operator[](size_type index) const noexcept;
constexpr reference front() noexcept;
constexpr const_reference front() const noexcept;
constexpr reference back() noexcept;
constexpr const_reference back() const noexcept;
constexpr pointer data() noexcept;
constexpr const_pointer data() const noexcept;
```

## 约束说明

使用下标前需保证 index < Size，读取首尾前需保证数组非空。在开启异常的纯 Host 编译单元中，可使用 [`at`](array_at.md) 检查下标。元素自身带有 volatile 时，访问结果保留 volatile；上述成员函数仅可通过非 volatile 的数组对象调用。

## 调用示例

### SIMD 编程

为两块输入补左右边界。控制段用可写的 front()、back() 修改首尾两个映射位置，用只读下标查表。4 个输出块依次为左、左、右、右。

每个块有 8 个连续的 `unsigned`。输入和输出是独立的 32 字节对齐缓冲区，每个输出块启动一个核。搬入完成后才由 MTE3 写回该块。

```cpp
#include <asc/std/array>
#include "c_api/asc_simd.h"

__global__ __vector__ void replicate_border_tiles(__gm__ unsigned* input, __gm__ unsigned* output)
{
    asc_init();
    constexpr unsigned tile_size = 8;
    const unsigned tile = block_idx;
    asc::std::array<unsigned, 4> map{{0, 0, 1, 0}};
    map.front() = map[1];
    map.back() = map[2];
    const auto& read = map;
    const unsigned source = read[tile];
    __ubuf__ unsigned local[tile_size];
    asc_copy_gm2ub(local, input + source * tile_size, sizeof(local));
    asc_sync_notify(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + tile * tile_size, local, sizeof(local));
    asc_sync();
}
```

### SIMT 编程

每个线程处理一个 RGB 像素，通过可写 data() 将三个通道存入数组，通过只读 front()、下标和 back() 按 BGR 写出。输入 [1, 2, 3, 4, 5, 6] 得到 [3, 2, 1, 6, 5, 4]。data() 指向数组首元素，与非空数组的 elements 存储相同。

按一维网格启动至少 `count` 个线程，输入和输出使用独立缓冲区。

```cpp
#include <asc/std/array>

__global__ void swap_rb(const unsigned* input, unsigned* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    asc::std::array<unsigned, 3> pixel{};
    const auto base = i * pixel.size();
    for (unsigned c = 0; c < pixel.size(); ++c) {
        pixel.data()[c] = input[base + c];
    }
    const auto& channels = pixel;
    output[base] = channels.back();
    output[base + 1] = channels[1];
    output[base + 2] = channels.front();
}
```

## 关联API

- [本头文件的接口列表](asc_std_array.md)
