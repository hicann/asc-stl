# asc::std::lcm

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

头文件路径为：`<asc/std/numeric>`。

`asc::std::lcm`计算两个整数的最小公倍数。

标准语义参考：[cppreference `numeric`](https://en.cppreference.com/w/cpp/header/numeric)。

## 函数原型

```cpp
namespace asc::std {
template<class T, class U> constexpr common_type_t<T, U> lcm(T left, U right);
} // namespace asc::std
```

## 参数说明

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `T` | 左操作数的整数类型；不含bool。 |
| `U` | 右操作数的整数类型；不含bool。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `left` | 输入 | 求最小公倍数的左整数操作数。 |
| `right` | 输入 | 求最小公倍数的右整数操作数。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `common_type_t<T, U>` | 返回两个整数的最小公倍数的计算结果。 |

## 约束说明

- 模板参数`T`、`U`须为整型且非`bool`，否则触发编译期断言。
- 两参数的绝对值与最小公倍数结果均须能由公共结果类型`common_type_t<T, U>`表示，违反该先决条件时结果不受保证。

## 调用示例

### SIMT · 求两个循环采样器的共同周期

两个采样器从同一时刻启动，分别每 a、b 步更新一次。一线程读取两个正周期，将它们的最小公倍数写成第一次再次同时更新的步数。输入 (6, 8)、(4, 12) 时输出 [24, 12]。最小公倍数须能用 unsigned 表示。

按一维网格启动至少 `count` 个线程。输入与输出使用独立缓冲区。

```cpp
#include <asc/std/numeric>

__global__ void common_period(const unsigned* input, unsigned* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    output[i] = asc::std::lcm(input[2 * i], input[2 * i + 1]);
}
```

### SIMD · 从交错 RGB 数据中搬出对齐分块

RGB 像素占 3 个 unsigned，搬运以 32 字节（8 个 unsigned）为单位。控制段用 lcm 在编译期求出最小整块长度 24 个元素，即 8 个完整像素。每核跳过一块再搬一块，使用 32 字节对齐且独立的 GM 缓冲区，输入需要 2 × count 块，输出需要 count 块。输入元素从 0 开始递增、count 为 2 时，输出为 24…47、72…95。

启动 `count` 个向量核，输入与输出使用独立缓冲区。

```cpp
#include <asc/std/numeric>
#include "c_api/asc_simd.h"

__global__ __vector__ void extract_rgb_tile(__gm__ unsigned* input, __gm__ unsigned* output, unsigned count)
{
    asc_init();
    const auto row = static_cast<asc::std::size_t>(block_idx);
    if (row >= count) {
        return;
    }
    constexpr unsigned elements = asc::std::lcm(3u, 32u / sizeof(unsigned));
    __ubuf__ unsigned staging[elements];
    asc_copy_gm2ub(staging, input + (2 * row + 1) * elements, sizeof(staging));
    asc_sync_notify(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + row * elements, staging, sizeof(staging));
    asc_sync();
}
```

## 关联API

- [本头文件的接口列表](asc_std_numeric.md)
