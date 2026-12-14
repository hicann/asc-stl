# asc::std::launder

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

头文件路径为：`<asc/std/new>`。单独包含`<asc/std/memory>`不提供此函数。

`asc::std::launder`在对象生命周期转换后取得可用于访问新对象的指针。

标准语义参考：[cppreference `launder`](https://en.cppreference.com/w/cpp/utility/launder)。

## 函数原型

```cpp
namespace asc::std {
template<class T> constexpr T* launder(T* pointer) noexcept;
}
```

从C++17起提供此单一模板，可用于Host、AI Core SIMD编程和AI Core SIMT编程的相应指针域。

## 参数说明

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `T` | 当前存活对象的类型，须满足对象类型及可达存储要求。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `pointer` | 输入 | 指向相应类型存活对象所在地址，须满足对象类型及存储可达性条件；不创建对象或延长生命周期。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `T*` | 指向相同存储地址中当前存活对象的指针。 |

## 约束说明

- 调用前须在给定地址已存在类型相容的存活对象，并满足存储可达性条件；本函数不分配存储、不开始对象生命周期。
- 返回指针的使用期受当前对象和底层存储的生命周期限制；销毁对象后不得再用它访问。
- 头文件及指针的执行位置和地址空间须匹配；此调用不进行GM/UB地址空间转换。

## 调用示例

### SIMD 编程：复用常量字段的分块记录

在原地址重建分块记录，再从旧的只读指针恢复新对象。由此得到该行需要从输入发布到输出的有效元素数。

每个矢量核处理一行。输入和输出行均占 8 个 int（32 字节），首地址按 32 字节对齐且缓冲区独立。lengths 中每行两个非负长度，和不超过 8。例如 [5,3] 搬运完整的 32 字节，[1,2] 只搬运前 12 字节，[0,0] 跳过该行。输出行中其余元素保留调用前的值。

```cpp
#include <asc/std/memory>
#include "c_api/asc_simd.h"
#include <asc/std/new>

namespace launder_record_simd_detail {
struct Tile { const int length; };

__aicore__ int valid_length(int a, int b)
{
    alignas(Tile) unsigned char bytes[sizeof(Tile)];
    auto* first = ::new (static_cast<void*>(bytes)) Tile{a};
    const Tile* saved = first;
    const int previous = first->length;
    asc::std::destroy_at(first);
    auto* second = ::new (static_cast<void*>(bytes)) Tile{b};
    const int combined = previous + asc::std::launder(saved)->length;
    asc::std::destroy_at(second);
    return combined;
}
}

__global__ __vector__ void launder_record_simd(
    __gm__ int* input, __gm__ const int* lengths, __gm__ int* output, unsigned rows)
{
    asc_init();
    const unsigned row = block_idx;
    if (row >= rows) { return; }
    const int count = launder_record_simd_detail::valid_length(lengths[2 * row], lengths[2 * row + 1]);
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

### SIMT 编程：复用常量字段的分块记录

在原地址重建分块记录，再从旧的只读指针恢复新对象。每个线程写出自身分块的有效长度。输入 [4,3,5,1] 输出 [7,6]。

网格至少覆盖 tiles 个线程，每个线程独立管理自身局部存储。 每块输入为相邻的两个非负长度，输出与输入分开存放。

```cpp
#include <asc/std/memory>
#include <asc/std/new>
#include "simt_api/asc_simt.h"

namespace launder_record_simt_detail {
struct Tile { const int length; };

CANN_ASC_STL_SIMT_API int valid_length(int a, int b)
{
    alignas(Tile) unsigned char bytes[sizeof(Tile)];
    auto* first = ::new (static_cast<void*>(bytes)) Tile{a};
    const Tile* saved = first;
    const int previous = first->length;
    asc::std::destroy_at(first);
    auto* second = ::new (static_cast<void*>(bytes)) Tile{b};
    const int combined = previous + asc::std::launder(saved)->length;
    asc::std::destroy_at(second);
    return combined;
}
}

__global__ void launder_record_simt(const int* input, int* output, unsigned tiles)
{
    const unsigned tile = blockIdx.x * blockDim.x + threadIdx.x;
    if (tile < tiles) {
        output[tile] = launder_record_simt_detail::valid_length(input[2 * tile], input[2 * tile + 1]);
    }
}
```

## 关联API

- [本接口所属的new头文件列表](../../language_support/asc_std_new/asc_std_new.md)
- [对象构造与销毁接口](asc_std_memory.md)
