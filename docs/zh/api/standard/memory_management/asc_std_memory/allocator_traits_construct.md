# asc::std::allocator_traits::construct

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

`asc::std::allocator_traits::construct`在已分配存储中按给定参数构造对象。

标准语义参考：[cppreference `memory`](https://en.cppreference.com/w/cpp/header/memory)。

## 函数原型

所属类型：[`asc::std::allocator_traits`](allocator_traits.md)。

```cpp
// asc::std::allocator_traits 类内的声明节选；模板形参和其他成员由所属类提供。
template<class T, class ...Args> static constexpr void construct(allocator_type& allocator, T* pointer, Args&&... args);
```

## 参数说明

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `T` | 被构造、销毁或管理的对象类型。 |
| `Args` | 传递给构造函数或可调用对象的实参类型列表。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `allocator` | 输入/输出 | 负责对象存储分配与释放的分配器。 |
| `pointer` | 输出 | 满足目标对象大小与对齐的未初始化存储地址；调用在该处开始对象生命周期，构造实参决定其初值。 |
| `args` | 输入 | 转发给对象构造或函数调用的实参列表。 |

## 返回值说明

无返回值。

## 约束说明

- `pointer`须提供足够且正确对齐的未初始化存储。实参按原值类别转发。
- 优先调用分配器可用的`construct`成员，否则直接在该地址构造`T`；不会自行执行uses-allocator参数注入。
- Device使用须保证对应构造和分配器操作可在该位置调用且不抛出异常。

## 调用示例

### SIMD 编程：管理分块暂存区

通过调用方提供的两元素资源取得暂存区，在已构造元素上计算分块有效长度，析构后归还原始容量。由此得到该行需要从输入发布到输出的有效元素数。

每个矢量核处理一行。输入和输出行均占 8 个 int（32 字节），首地址按 32 字节对齐且缓冲区独立。lengths 中每行两个非负长度，和不超过 8。例如 [5,3] 搬运完整的 32 字节，[1,2] 只搬运前 12 字节，[0,0] 跳过该行。输出行中其余元素保留调用前的值。

```cpp
#include <asc/std/memory>
#include "c_api/asc_simd.h"

namespace allocator_traits_construct_record_simd_detail {
template<class T>
struct Pool {
    using value_type = T;
    T* slots;
    unsigned* reserved;
    __aicore__ T* allocate(asc::std::size_t n)
    {
        if (*reserved || n == 0 || n > 2) { return nullptr; }
        *reserved = static_cast<unsigned>(n);
        return slots;
    }
    __aicore__ void deallocate(T* p, asc::std::size_t n) noexcept
    {
        if (p == slots && *reserved == n) { *reserved = 0; }
    }
    __aicore__ asc::std::size_t max_size() const noexcept { return 2; }
};

__aicore__ int valid_length(int a, int b)
{
    int words[2]{};
    unsigned reserved = 0;
    Pool<int> pool{words, &reserved};
    using Traits = asc::std::allocator_traits<Pool<int>>;
    int* p = Traits::allocate(pool, 2);
    Traits::construct(pool, p, a);
    Traits::construct(pool, p + 1, b);
    const int result = p[0] + p[1];
    Traits::destroy(pool, p + 1);
    Traits::destroy(pool, p);
    Traits::deallocate(pool, p, 2);
    return reserved == 0 ? result : -1;
}
}

__global__ __vector__ void allocator_traits_construct_record_simd(
    __gm__ int* input, __gm__ const int* lengths, __gm__ int* output, unsigned rows)
{
    asc_init();
    const unsigned row = block_idx;
    if (row >= rows) { return; }
    const int count = allocator_traits_construct_record_simd_detail::valid_length(lengths[2 * row], lengths[2 * row + 1]);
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

### SIMT 编程：管理分块暂存区

通过调用方提供的两元素资源取得暂存区，在已构造元素上计算分块有效长度，析构后归还原始容量。每个线程写出自身分块的有效长度。输入 [4,3,5,1] 输出 [7,6]。

网格至少覆盖 tiles 个线程，每个线程独立管理自身局部存储。 每块输入为相邻的两个非负长度，输出与输入分开存放。

```cpp
#include <asc/std/memory>
#include "simt_api/asc_simt.h"

namespace allocator_traits_construct_record_simt_detail {
template<class T>
struct Pool {
    using value_type = T;
    T* slots;
    unsigned* reserved;
    CANN_ASC_STL_SIMT_API T* allocate(asc::std::size_t n)
    {
        if (*reserved || n == 0 || n > 2) { return nullptr; }
        *reserved = static_cast<unsigned>(n);
        return slots;
    }
    CANN_ASC_STL_SIMT_API void deallocate(T* p, asc::std::size_t n) noexcept
    {
        if (p == slots && *reserved == n) { *reserved = 0; }
    }
    CANN_ASC_STL_SIMT_API asc::std::size_t max_size() const noexcept { return 2; }
};

CANN_ASC_STL_SIMT_API int valid_length(int a, int b)
{
    int words[2]{};
    unsigned reserved = 0;
    Pool<int> pool{words, &reserved};
    using Traits = asc::std::allocator_traits<Pool<int>>;
    int* p = Traits::allocate(pool, 2);
    Traits::construct(pool, p, a);
    Traits::construct(pool, p + 1, b);
    const int result = p[0] + p[1];
    Traits::destroy(pool, p + 1);
    Traits::destroy(pool, p);
    Traits::deallocate(pool, p, 2);
    return reserved == 0 ? result : -1;
}
}

__global__ void allocator_traits_construct_record_simt(const int* input, int* output, unsigned tiles)
{
    const unsigned tile = blockIdx.x * blockDim.x + threadIdx.x;
    if (tile < tiles) {
        output[tile] = allocator_traits_construct_record_simt_detail::valid_length(input[2 * tile], input[2 * tile + 1]);
    }
}
```

## 关联API

- [`asc::std::allocator_traits`](allocator_traits.md)
- [本头文件的接口列表](asc_std_memory.md)
