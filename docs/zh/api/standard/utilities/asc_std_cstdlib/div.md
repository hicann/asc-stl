# asc::std::div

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

头文件路径为：`<asc/std/cstdlib>`。

`asc::std::div`同时计算整数商和余数并返回对应结果结构。

标准语义参考：[cppreference `cstdlib`](https://en.cppreference.com/w/cpp/header/cstdlib)。

## 函数原型

### 原型1

```cpp
namespace asc::std {
constexpr div_t div(int numerator, int denominator) noexcept;
} // namespace asc::std
```

### 原型2

```cpp
namespace asc::std {
constexpr ldiv_t div(long numerator, long denominator) noexcept;
} // namespace asc::std
```

### 原型3

```cpp
namespace asc::std {
constexpr lldiv_t div(long long numerator, long long denominator) noexcept;
} // namespace asc::std
```

## 参数说明

### 原型1的参数

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `numerator` | 输入 | `int` 类型的被除数。 |
| `denominator` | 输入 | `int` 类型的除数。 |

### 原型2的参数

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `numerator` | 输入 | `long` 类型的被除数。 |
| `denominator` | 输入 | `long` 类型的除数。 |

### 原型3的参数

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `numerator` | 输入 | `long long` 类型的被除数。 |
| `denominator` | 输入 | `long long` 类型的除数。 |

## 返回值说明

| 适用原型 | 返回值类型 | 含义 |
| --- | --- | --- |
| 原型1 | `div_t` | `quot` 保存商，`rem` 保存余数，两者均为 `int`。 |
| 原型2 | `ldiv_t` | `quot` 保存商，`rem` 保存余数，两者均为 `long`。 |
| 原型3 | `lldiv_t` | `quot` 保存商，`rem` 保存余数，两者均为 `long long`。 |

## 约束说明

除数必须非零，商必须能用结果类型表示。开启断言时，零除数和有符号最小值除以 `-1` 会触发诊断。关闭断言时，零除数仍按 `1` 处理。

## 调用示例

### SIMT · 将扁平下标还原为像素坐标

输入是行宽为 8 的非负像素下标。商为行，余数为列。一维网格每线程处理一项。对输入 `[0, 7, 8, 19]`，连续输出 `[0, 0, 0, 7, 1, 0, 2, 3]`。

```cpp
#include <asc/std/cstdlib>
#include <asc/std/cstddef>

__global__ void pixel_coordinates(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int position = input[i];
    const asc::std::div_t location = asc::std::div(position, 8);
    output[2 * i] = static_cast<int>(location.quot);
    output[2 * i + 1] = static_cast<int>(location.rem);
}
```

### SIMD · 从双通道分块中提取第一个通道

每条记录由两个连续的 8 整数通道组成。向量核用 `div` 将源分块号拆为记录号和通道号，仅搬出每条记录的第一个通道。按 `count` 个记录启动 `2 × count` 个核。输入、输出分别按 32 字节对齐。输入 `0…31` 的两条记录得到 `0…7` 和 `16…23`。

```cpp
#include <asc/std/cstdlib>
#include <asc/std/cstddef>
#include "c_api/asc_simd.h"

__global__ __vector__ void gather_channel_zero(__gm__ int* data, __gm__ int* output, unsigned count)
{
    asc_init();
    const auto tile = static_cast<int>(block_idx);
    const auto location = asc::std::div(tile, 2);
    const auto row = static_cast<asc::std::size_t>(location.quot);
    if (row >= count || location.rem != 0) {
        return;
    }
    __ubuf__ int channel[8];
    asc_copy_gm2ub(channel, data + 16 * row, sizeof(channel));
    asc_sync_notify(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 8 * row, channel, sizeof(channel));
    asc_sync();
}
```

## 关联API

- [本头文件的接口列表](asc_std_cstdlib.md)
