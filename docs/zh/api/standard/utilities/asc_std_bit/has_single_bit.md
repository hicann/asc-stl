# asc::std::has_single_bit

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

头文件路径为：`<asc/std/bit>`。

`asc::std::has_single_bit`判断无符号值是否恰有一个二进制位为 1。

标准语义参考：[cppreference `bit`](https://en.cppreference.com/w/cpp/header/bit)。

## 函数原型

```cpp
namespace asc::std {
template<class T> [[nodiscard]] constexpr bool has_single_bit(T value) noexcept;
} // namespace asc::std
```

## 参数说明

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `T` | 无符号整数类型。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入 | 待判断的无符号整数值；判断其是否恰有一个二进制位为1（即2的幂）。 |

## 返回值说明

| 返回类型 | 含义 |
| --- | --- |
| `bool` | 输入恰有一位为 1 时返回 true；输入 0 时返回 false。 |

## 约束说明

可传入 `unsigned char`、`unsigned short`、`unsigned int`、`unsigned long` 或 `unsigned long long`。编译目标启用 128 位整数扩展时也接受 `__uint128_t`。

## 调用示例

### SIMT 编程：确定环形窗口的写入位置

输入按对给出每个环形窗口的容量和逻辑写入序号，各为 32 位无符号整数。容量是二次幂时用位掩码取模；其他非零容量走普通取模。容量 0 表示没有可写位置，以 `0xffffffffu` 返回。输入 `[(8, 11), (6, 11), (0, 11)]`，输出 `[3, 5, 0xffffffff]`。

按一维网格启动至少 `count` 个线程。输入、输出使用独立缓冲区，超出任务数的线程直接返回。

```cpp
#include <asc/std/bit>
#include <asc/std/cstddef>

__global__ void select_ring_slots(const unsigned* rings, unsigned* slots, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const unsigned capacity = rings[2 * i];
    const unsigned position = rings[2 * i + 1];
    if (capacity == 0) {
        slots[i] = 0xffffffffu;
        return;
    }
    slots[i] = asc::std::has_single_bit(capacity) ? position & (capacity - 1) : position % capacity;
}
```

### SIMD 编程：从循环缓存中依次取出特征块

循环缓存内每块含连续 8 个 `unsigned`。输入容纳 `capacity × 8` 个元素，独立输出容纳每个启动核 8 个元素，二者都按 32 字节对齐。每核从逻辑起点 `first` 起处理一块。控制段根据容量选择取模方式，再用 DMA 搬运。容量为 4、`first = 3` 时启动两核，输出按顺序得到第 3 块和第 0 块。容量为 0 时不读写。

```cpp
#include <asc/std/bit>
#include <asc/std/cstddef>
#include "c_api/asc_simd.h"

__global__ __vector__ void read_ring_tiles(__gm__ unsigned* ring, __gm__ unsigned* output,
                                           unsigned capacity, unsigned first)
{
    asc_init();
    if (capacity == 0) {
        return;
    }
    const asc::std::size_t i = block_idx;
    const auto logical = i + first;
    const auto slot = asc::std::has_single_bit(capacity) ? logical & (capacity - 1) : logical % capacity;
    __ubuf__ unsigned tile[8];
    asc_copy_gm2ub(tile, ring + 8 * slot, sizeof(tile));
    asc_sync_notify(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 8 * i, tile, sizeof(tile));
    asc_sync();
}
```

## 关联API

- [本头文件的接口列表](asc_std_bit.md)

[完整使用示例](../../../../../../examples/standard/bit_flags/README.md)。
