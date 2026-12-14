# asc::std::addressof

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

头文件路径为：`<asc/std/memory>`。

`asc::std::addressof`取得对象实际地址而不调用重载的取地址运算符。

标准语义参考：[cppreference `memory`](https://en.cppreference.com/w/cpp/header/memory)。

## 函数原型

```cpp
namespace asc::std {
template<typename T> [[nodiscard]] constexpr T* addressof(T& value) noexcept;
} // namespace asc::std
```

## 参数说明

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `T` | 待取实际地址的对象类型。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入 | 待取实际地址的对象（左值）；即使其类型重载了operator& 也不调用该重载。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `T *` | 返回对象实际地址而不调用重载的取地址运算符。 |

## 约束说明

- 支持原始指针和用户自定义fancy pointer，接口自身不分配内存。

## 调用示例

### SIMD 编程：取出实际分块记录地址

分块记录重载了一元 &。addressof 返回实际对象地址，可用于修改有效元素数。由此得到该行需要从输入发布到输出的有效元素数。

每个矢量核处理一行。输入和输出行均占 8 个 int（32 字节），首地址按 32 字节对齐且缓冲区独立。lengths 中每行两个非负长度，和不超过 8。例如 [5,3] 搬运完整的 32 字节，[1,2] 只搬运前 12 字节，[0,0] 跳过该行。输出行中其余元素保留调用前的值。

```cpp
#include <asc/std/memory>
#include "c_api/asc_simd.h"

namespace addressof_record_simd_detail {
struct Tile {
    int count;
    __aicore__ int* operator&() { return nullptr; }
};

__aicore__ int valid_length(int a, int b)
{
    Tile tile{a};
    auto* record = asc::std::addressof(tile);
    record->count += b;
    return record->count;
}
}

__global__ __vector__ void addressof_record_simd(
    __gm__ int* input, __gm__ const int* lengths, __gm__ int* output, unsigned rows)
{
    asc_init();
    const unsigned row = block_idx;
    if (row >= rows) { return; }
    const int count = addressof_record_simd_detail::valid_length(lengths[2 * row], lengths[2 * row + 1]);
    if (count <= 0 || count > 8) { return; }

    __ubuf__ int values[8];
    const unsigned bytes = static_cast<unsigned>(count) * sizeof(int);
    asc_copy_gm2ub_align(values, input + 8 * row, bytes);
    asc_sync_notify(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm_align(output + 8 * row, values, bytes);
    asc_sync();
}
```

### SIMT 编程：取出实际分块记录地址

分块记录重载了一元 &。addressof 返回实际对象地址，可用于修改有效元素数。每个线程写出自身分块的有效长度。输入 [4,3,5,1] 输出 [7,6]。

网格至少覆盖 tiles 个线程，每个线程独立管理自身局部存储。 每块输入为相邻的两个非负长度，输出与输入分开存放。

```cpp
#include <asc/std/memory>
#include "simt_api/asc_simt.h"

namespace addressof_record_simt_detail {
struct Tile {
    int count;
    CANN_ASC_STL_SIMT_API int* operator&() { return nullptr; }
};

CANN_ASC_STL_SIMT_API int valid_length(int a, int b)
{
    Tile tile{a};
    auto* record = asc::std::addressof(tile);
    record->count += b;
    return record->count;
}
}

__global__ void addressof_record_simt(const int* input, int* output, unsigned tiles)
{
    const unsigned tile = blockIdx.x * blockDim.x + threadIdx.x;
    if (tile < tiles) {
        output[tile] = addressof_record_simt_detail::valid_length(input[2 * tile], input[2 * tile + 1]);
    }
}
```

## 关联API

- [本头文件的接口列表](asc_std_memory.md)
