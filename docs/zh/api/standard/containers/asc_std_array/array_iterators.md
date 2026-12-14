# asc::std::array — `begin`, `end`, `cbegin`, `cend`, `rbegin`, `rend`, `crbegin`, `crend`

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

正向遍历从首元素开始，end 和 cend 是尾元素之后的位置。反向遍历从尾元素开始，越过首元素后到达反向终点。以 c 开头的接口以及通过 const 数组调用的接口均提供只读访问。

## 声明

```cpp
constexpr iterator begin() noexcept;
constexpr const_iterator begin() const noexcept;
constexpr const_iterator cbegin() const noexcept;
constexpr iterator end() noexcept;
constexpr const_iterator end() const noexcept;
constexpr const_iterator cend() const noexcept;
constexpr reverse_iterator rbegin() noexcept;
constexpr const_reverse_iterator rbegin() const noexcept;
constexpr const_reverse_iterator crbegin() const noexcept;
constexpr reverse_iterator rend() noexcept;
constexpr const_reverse_iterator rend() const noexcept;
constexpr const_reverse_iterator crend() const noexcept;
```

## 约束说明

可沿遍历方向对非空数组的迭代器作差。空数组的每对起点和终点都相等，可直接比较；只有指向元素的迭代器才可以解引用。

## 调用示例

### SIMD 编程

三个输入块原来按深度从前到后存放。控制段从只读映射表的反向起点按核号取源块，三个核写出后、中、前三块；crend() 表示反向区间的终点。

每个块有 8 个连续的 `unsigned`。输入和输出是独立的 32 字节对齐缓冲区，每个输出块启动一个核。搬入完成后才由 MTE3 写回该块。

```cpp
#include <asc/std/array>
#include "c_api/asc_simd.h"

__global__ __vector__ void flip_tile_stack(__gm__ unsigned* input, __gm__ unsigned* output)
{
    asc_init();
    constexpr unsigned tile_size = 8;
    const unsigned tile = block_idx;
    const asc::std::array<unsigned, 3> order{{0, 1, 2}};
    if (tile >= order.crend() - order.crbegin()) {
        return;
    }
    const unsigned source = *(order.crbegin() + tile);
    __ubuf__ unsigned local[tile_size];
    asc_copy_gm2ub(local, input + source * tile_size, sizeof(local));
    asc_sync_notify(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + tile * tile_size, local, sizeof(local));
    asc_sync();
}
```

### SIMT 编程

每个线程翻转一组三个相邻采样点，用可写正向迭代器读入，用只读反向迭代器写出。输入 [2, 5, 9, 1, 3, 8] 得到 [9, 5, 2, 8, 3, 1]。end() 和 rend() 都是遍历终点。

按一维网格启动至少 `count` 个线程，输入和输出使用独立缓冲区。

```cpp
#include <asc/std/array>

__global__ void mirror_triplets(const unsigned* input, unsigned* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    asc::std::array<unsigned, 3> window{};
    const auto base = i * window.size();
    const unsigned* src = input + base;
    for (auto it = window.begin(); it != window.end(); ++it) {
        *it = *src++;
    }
    const auto& read = window;
    unsigned* dst = output + base;
    for (auto it = read.rbegin(); it != read.rend(); ++it) {
        *dst++ = *it;
    }
}
```

## 关联API

- [本头文件的接口列表](asc_std_array.md)
