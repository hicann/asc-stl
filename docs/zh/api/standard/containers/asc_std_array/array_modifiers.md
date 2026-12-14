# asc::std::array — `fill`, `swap`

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

fill 把 value 赋给每个元素，返回 void。成员 swap 逐项交换两个数组的元素，这两个数组的元素类型和长度须相同。原先指向其中一个数组的指针仍指向该数组，并可读取交换后的值。

## 声明

```cpp
// array<T, Size>, Size > 0
constexpr void fill(const T& value);
constexpr void swap(array& other) noexcept(is_nothrow_swappable_v<T>);

// array<T, 0>
constexpr void fill(const T& value) noexcept;
constexpr void swap(array& other) noexcept;

// namespace asc::std
template<class T, size_t Size, enable_if_t<Size == 0 || is_nothrow_swappable_v<T>, int> = 0>
constexpr void swap(array<T, Size>& left, array<T, Size>& right) noexcept(noexcept(left.swap(right)));
```

## 约束说明

非空数组的专用自由函数 swap 要求元素交换不会抛出异常；零长度数组的该重载可参与匹配。零长度特化的两个成员操作对非 const 元素均为空操作，对 const 元素调用会触发编译期检查。

## 调用示例

### SIMD 编程

四个输入平面包含两个双通道组。前两核沿用原顺序，后两核用成员 swap 将逆序映射选为当前映射，输出平面依次来自 0、1、3、2。

每个块有 8 个连续的 `unsigned`。输入和输出是独立的 32 字节对齐缓冲区，每个输出块启动一个核。搬入完成后才由 MTE3 写回该块。

```cpp
#include <asc/std/array>
#include "c_api/asc_simd.h"

__global__ __vector__ void select_plane_layout(__gm__ unsigned* input, __gm__ unsigned* output)
{
    asc_init();
    constexpr unsigned tile_size = 8;
    const unsigned tile = block_idx;
    asc::std::array<unsigned, 2> order{{0, 1}};
    asc::std::array<unsigned, 2> reverse{{1, 0}};
    const unsigned pair = tile / 2;
    if (pair == 1) {
        order.swap(reverse);
    }
    const unsigned source = pair * 2 + order[tile % 2];
    __ubuf__ unsigned local[tile_size];
    asc_copy_gm2ub(local, input + source * tile_size, sizeof(local));
    asc_sync_notify(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + tile * tile_size, local, sizeof(local));
    asc_sync();
}
```

### SIMT 编程

每个线程按一个 0/1 标志选择 RGB 输出。背景用 fill 初始化为黑色，前景用自由函数 swap 把前景色换入当前像素。标志 [1, 0] 输出 [8, 16, 32, 0, 0, 0]。

按一维网格启动至少 `count` 个线程，输入和输出使用独立缓冲区。

```cpp
#include <asc/std/array>

__global__ void paint_masked_rgb(const unsigned* input, unsigned* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    asc::std::array<unsigned, 3> pixel{};
    pixel.fill(0);
    if (input[i] != 0) {
        asc::std::array<unsigned, 3> foreground{{8, 16, 32}};
        asc::std::swap(pixel, foreground);
    }
    for (unsigned c = 0; c < pixel.size(); ++c) {
        output[i * pixel.size() + c] = pixel[c];
    }
}
```

## 关联API

- [本头文件的接口列表](asc_std_array.md)
