# asc::std::span 的元素访问、容量与迭代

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

视图保存连续元素的位置。下面的成员均可通过 const 视图调用。

## 声明

```cpp
constexpr pointer data() const noexcept;
constexpr reference front() const noexcept;
constexpr reference back() const noexcept;
constexpr reference operator[](size_type index) const noexcept;
constexpr size_type size() const noexcept;
constexpr size_type size_bytes() const noexcept;
constexpr bool empty() const noexcept;
constexpr iterator begin() const noexcept;
constexpr iterator end() const noexcept;
constexpr reverse_iterator rbegin() const noexcept;
constexpr reverse_iterator rend() const noexcept;
```

## 约束说明

在开启异常的纯 Host 编译单元中，可使用 [`at`](span_at.md) 检查下标。

`front()` 和 `back()` 要求视图非空，`operator[]` 要求 `index < size()`。开启库断言时检查这些条件。`end()` 和 `rend()` 不可解引用。

## 调用示例

### SIMD 编程

每行有 8 个 unsigned，每核处理一行。控制段用两个视图的 data()、size_bytes() 安排 GM 与 UB 搬运，用 size() 告知向量函数有效元素数。向量函数为该行所有元素加 1。输入两行 0…7、8…15 时，输出 1…8、9…16。

一行启动一个向量核，count 为输出行数。输入、输出使用独立且 32 字节对齐的 GM 缓冲区。

```cpp
#include <asc/std/span>
#include "c_api/asc_simd.h"

__simd_vf__ inline void add_one(__ubuf__ unsigned* data, unsigned elements)
{
    vector_bool mask = asc_update_mask_b32(elements);
    vector_uint32_t values;
    asc_loadalign(values, data);
    asc_add_scalar(values, values, 1u, mask);
    asc_storealign(data, values, mask);
}

__global__ __vector__ void add_row_bias(__gm__ unsigned* input, __gm__ unsigned* output, unsigned count)
{
    asc_init();
    const auto row = static_cast<asc::std::size_t>(block_idx);
    if (row >= count) {
        return;
    }
    const asc::std::span<__gm__ unsigned, 8> src(input + 8 * row, 8);
    __ubuf__ unsigned staging[8];
    const asc::std::span<__ubuf__ unsigned, 8> local(staging, 8);
    asc_copy_gm2ub(local.data(), src.data(), src.size_bytes());
    asc_sync_notify(PIPE_MTE2, PIPE_V, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_V, EVENT_ID0);
    add_one(local.data(), local.size());
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 8 * row, local.data(), local.size_bytes());
    asc_sync();
}
```

### SIMT 编程

每线程翻转一行三个相邻采样点。只读 span 的 rbegin() 从末元素开始，rend() 标记遍历终点。输出 span 的 begin() 从行首写入。输入 [1, 2, 3, 7, 8, 9] 输出 [3, 2, 1, 9, 8, 7]。

使用一维网格，线程数至少为 `count`。输入输出缓冲区独立，分别容纳上述各组的全部元素。

```cpp
#include <asc/std/span>

__global__ void flip_scanlines(const unsigned* input, unsigned* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const asc::std::span<const unsigned, 3> src(input + 3 * i, 3);
    const asc::std::span<unsigned> dst(output + 3 * i, src.size());
    auto next = dst.begin();
    for (auto it = src.rbegin(); it != src.rend(); ++it) {
        *next++ = *it;
    }
}
```

## 关联API

- [asc::std::span](span.md)
- [本头文件的接口列表](asc_std_span.md)
