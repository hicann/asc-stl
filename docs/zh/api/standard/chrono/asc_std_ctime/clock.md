# asc::std::clock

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

头文件路径为：`<asc/std/ctime>`。

`asc::std::clock`在 Host 上读取进程使用的处理器时间，在设备上读取当前执行单元的计数器。

标准语义参考：[cppreference `ctime`](https://en.cppreference.com/w/cpp/header/ctime)。

## 函数原型

```cpp
namespace asc::std {
clock_t clock() noexcept;
} // namespace asc::std
```

## 参数说明

无参数。

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `clock_t` | 在 Host 上读取进程使用的处理器时间，在设备上读取当前执行单元的计数器。 |

## 约束说明

SIMD Kernel 读取 get_sys_cnt，SIMT Kernel 读取 clock64。比较同一计数器的读数，考虑回绕；换算为秒要依据目标计数器的时基。

Host 转发到系统 ::clock()，返回进程消耗的处理器时间；系统无法提供该值时可返回 clock_t(-1)。

## 调用示例

### SIMT · 记录窗口累加的本地 tick 数

每个线程对一行 4 个字节值（以整数保存）求和。相邻两个输出分别是和及同一线程两次 `clock()` 的 tick 差；计数饱和到 `INT_MAX`。输入 `[1,2,3,4]` 的和为 10，实际 tick 数由硬件执行决定。

```cpp
#include <asc/std/ctime>
#include <asc/std/cstddef>

__global__ void measure_window_sum(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const auto begin = static_cast<unsigned long long>(asc::std::clock());
    int sum = 0;
    for (unsigned j = 0; j < 4; ++j) {
        sum += input[4 * i + j];
    }
    const auto ticks = static_cast<unsigned long long>(asc::std::clock()) - begin;
    output[2 * i] = sum;
    output[2 * i + 1] = ticks > 2147483647ULL ? 2147483647 : static_cast<int>(ticks);
}
```

### SIMD · 记录向量核搬运一行特征所用的 tick

每核搬运 8 个整数，在同一核内读取两次 `clock()`，第二次读取前等待搬运结束。为每行分配 16 个输出整数，前 8 个存数据，第 9 个存饱和到 `INT_MAX` 的本地 tick 差，余下清零。输入、输出首地址均按 32 字节对齐，启动 `count` 个向量核。

```cpp
#include <asc/std/ctime>
#include "c_api/asc_simd.h"

__global__ __vector__ void time_feature_copy(__gm__ int* data, __gm__ int* output, unsigned count)
{
    asc_init();
    const auto row = static_cast<asc::std::size_t>(block_idx);
    if (row >= count) {
        return;
    }
    __ubuf__ int tile[8], report[8];
    const auto begin = static_cast<unsigned long long>(asc::std::clock());
    asc_copy_gm2ub(tile, data + 8 * row, sizeof(tile));
    asc_sync_notify(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 16 * row, tile, sizeof(tile));
    asc_sync();
    const auto ticks = static_cast<unsigned long long>(asc::std::clock()) - begin;
    report[0] = ticks > 2147483647ULL ? 2147483647 : static_cast<int>(ticks);
    for (unsigned j = 1; j < 8; ++j) {
        report[j] = 0;
    }
    asc_sync_notify(PIPE_S, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_S, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 16 * row + 8, report, sizeof(report));
    asc_sync();
}
```

## 关联API

- [本头文件的接口列表](asc_std_ctime.md)
