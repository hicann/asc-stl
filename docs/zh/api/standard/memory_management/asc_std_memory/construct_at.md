# asc::std::construct_at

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

`asc::std::construct_at`在调用方提供且满足`T`对齐要求的存储中，以转发的实参构造`T`对象。构造成功后可通过返回指针访问该对象；对象生命周期结束时可调用`destroy_at`。

标准语义参考：[cppreference `memory`](https://en.cppreference.com/w/cpp/header/memory)。

## 函数原型

```cpp
namespace asc::std {
template<class T, class ...Args> constexpr T* construct_at(T* location, Args&&... args);
} // namespace asc::std
```

## 参数说明

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `T` | 要在目标存储中构造的对象类型。 |
| `Args` | 传给`T`构造函数的实参类型列表。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `location` | 输出 | 满足目标对象大小与对齐的未初始化存储地址；调用在该处开始对象生命周期，构造实参决定其初值。 |
| `args` | 输入/输出 | 按原值类别转发，以圆括号直接初始化 `T`。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `T *` | 返回指向新构造对象的指针，其地址与`location`相同。 |

## 约束说明

- 存储由调用方提供并满足对齐要求。
- 在启用异常的 Host 上，构造异常会传播给调用方。Device 上的构造须不抛出异常。

## 调用示例

### SIMD 编程：原位构造分块范围

等到起点和长度都已知，再在已对齐的局部空间开始分块描述符的生命周期。由此得到该行需要从输入发布到输出的有效元素数。

每个矢量核处理一行。输入和输出行均占 8 个 int（32 字节），首地址按 32 字节对齐且缓冲区独立。lengths 中每行两个非负长度，和不超过 8。例如 [5,3] 搬运完整的 32 字节，[1,2] 只搬运前 12 字节，[0,0] 跳过该行。输出行中其余元素保留调用前的值。

```cpp
#include <asc/std/memory>
#include "c_api/asc_simd.h"

namespace construct_at_record_simd_detail {
struct Bounds {
    int begin;
    int length;
    __aicore__ Bounds(int start, int count) : begin(start), length(count) {}
};

__aicore__ int valid_length(int a, int b)
{
    alignas(Bounds) unsigned char bytes[sizeof(Bounds)];
    auto* tile = asc::std::construct_at(reinterpret_cast<Bounds*>(bytes), a, b);
    const int end = tile->begin + tile->length;
    asc::std::destroy_at(tile);
    return end;
}
}

__global__ __vector__ void construct_at_record_simd(
    __gm__ int* input, __gm__ const int* lengths, __gm__ int* output, unsigned rows)
{
    asc_init();
    const unsigned row = block_idx;
    if (row >= rows) { return; }
    const int count = construct_at_record_simd_detail::valid_length(lengths[2 * row], lengths[2 * row + 1]);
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

### SIMT 编程：原位构造分块范围

等到起点和长度都已知，再在已对齐的局部空间开始分块描述符的生命周期。每个线程写出自身分块的有效长度。输入 [4,3,5,1] 输出 [7,6]。

网格至少覆盖 tiles 个线程，每个线程独立管理自身局部存储。 每块输入为相邻的两个非负长度，输出与输入分开存放。

```cpp
#include <asc/std/memory>
#include "simt_api/asc_simt.h"

namespace construct_at_record_simt_detail {
struct Bounds {
    int begin;
    int length;
    CANN_ASC_STL_SIMT_API Bounds(int start, int count) : begin(start), length(count) {}
};

CANN_ASC_STL_SIMT_API int valid_length(int a, int b)
{
    alignas(Bounds) unsigned char bytes[sizeof(Bounds)];
    auto* tile = asc::std::construct_at(reinterpret_cast<Bounds*>(bytes), a, b);
    const int end = tile->begin + tile->length;
    asc::std::destroy_at(tile);
    return end;
}
}

__global__ void construct_at_record_simt(const int* input, int* output, unsigned tiles)
{
    const unsigned tile = blockIdx.x * blockDim.x + threadIdx.x;
    if (tile < tiles) {
        output[tile] = construct_at_record_simt_detail::valid_length(input[2 * tile], input[2 * tile + 1]);
    }
}
```

## 关联API

- [asc::std::destroy_at](destroy_at.md)
