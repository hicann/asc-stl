# asc::std::apply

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

头文件路径为：`<asc/std/tuple>`。

`asc::std::apply`把tuple元素展开为函数对象的实参并调用。

标准语义参考：[cppreference `tuple`](https://en.cppreference.com/w/cpp/header/tuple)。

## 函数原型

```cpp
namespace asc::std {
template<class Function, class Tuple> constexpr decltype(auto) apply(Function&& function, Tuple&& value);
} // namespace asc::std
```

## 参数说明

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `Function` | 接收展开后的tuple-like元素的可调用对象类型。 |
| `Tuple` | 提供tuple_size及get的tuple-like实参类型。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `function` | 输入/输出 | 被调用的可调用对象；tuple的各元素按序展开为其实参（按invoke语义调用），返回其调用结果。 |
| `value` | 输入/输出 | 被展开调用的tuple对象；其各元素按序作为调用实参，右值元素被移动，移动后处于有效但未指定状态。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `decltype(auto)` | 返回将tuple元素展开后调用函数对象的结果。 |

## 约束说明

- 工具本身不额外分配容器存储；元素构造、赋值、交换或传入可调用体仍可按其自身语义分配或抛出，不能据此保证整个调用不分配。

## 调用示例

### SIMT · 按形状描述符计算元素数

将二维形状直接展开为乘积函数的参数。 一维网格每线程处理一条。输入 `[[3,8],[0,4]]` 得到 `[[24],[0]]`。

```cpp
#include <asc/std/tuple>
#include <asc/std/cstddef>

__global__ void tile_tuple_apply(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int* row = input + 2 * i;
    const auto shape = asc::std::make_tuple(row[0], row[1]);
    output[i] = asc::std::apply([](int h, int w) { return h * w; }, shape);
}
```

### SIMD · 取出每行右半分块

每核用布局元组中的行号、步长和列偏移计算 GM 地址，再以 DMA 搬出一行的后 8 项。输入每行 16 个整数，输出每行 8 个整数。两个缓冲区均按 32 字节对齐，按行数启动向量核。

```cpp
#include <asc/std/tuple>
#include <asc/std/cstddef>
#include "c_api/asc_simd.h"

__global__ __vector__ void copy_tuple_tile(__gm__ int* input, __gm__ int* output, unsigned count)
{
    asc_init();
    const auto row = static_cast<asc::std::size_t>(block_idx);
    if (row >= count) {
        return;
    }
    const auto layout = asc::std::make_tuple(row, asc::std::size_t{16}, asc::std::size_t{8});
    const auto offset = asc::std::apply([](auto r, auto stride, auto column) { return r * stride + column; }, layout);
    __ubuf__ int tile[8];
    asc_copy_gm2ub(tile, input + offset, sizeof(tile));
    asc_sync_notify(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 8 * row, tile, sizeof(tile));
    asc_sync();
}
```

## 关联API

- [本头文件的接口列表](asc_std_tuple.md)
