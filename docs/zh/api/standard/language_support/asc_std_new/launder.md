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
| `T` | 指针指向的对象类型，可带 `const` 或 `volatile`。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `pointer` | 输入 | 一个 `T*`。其地址上必须已有类型与 `T` 相同（可有不同的 `const` 或 `volatile` 限定）且仍在生存期内的对象。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `T*` | 指向相同存储地址中当前存活对象的指针。 |

## 约束说明

- 调用前须在给定地址已存在类型相容的存活对象，并满足存储可达性条件；本函数不分配存储、不开始对象生命周期。
- 返回指针的使用期受当前对象和底层存储的生命周期限制；销毁对象后不得再用它访问。
- 头文件及指针的执行位置和地址空间须匹配；此调用不进行GM/UB地址空间转换。

传入指针所指的活对象可以带 const 或 volatile 限定；T 必须是对象类型。不能传入空指针、void 指针或函数指针，也不能借此获取原指针无法到达的存储。

## 调用示例

### SIMD 编程：在同一存储中更新量化参数

先结束旧系数记录的生命周期，再在原存储构造替换记录。通过保存的指针调用 launder，在读取替换系数时保留 cv 限定。输入 [2,9,11,3] 输出 [9,3]。

输入将各分块的两个 int 连续存放，输出每块一个结果；两者独立且首地址按 32 字节对齐。每个矢量核把最多 8 对输入一次搬入 UB，在本核处理记录后批量写回。11 个分块启动 2 个核，分别处理 8 对和 3 对，尾核只写 3 个结果。

```cpp
#include <asc/std/new>
#include "c_api/asc_simd.h"
#include <asc/std/type_traits>

namespace launder_tiles_simd_detail {
struct Coefficient { const int value; };

__aicore__ int process(int a, int b)
{
    alignas(Coefficient) unsigned char bytes[sizeof(Coefficient)];
    auto* previous = ::new (static_cast<void*>(bytes)) Coefficient{a};
    const Coefficient* read_only = previous;
    volatile Coefficient* observed = previous;
    const volatile Coefficient* inspected = previous;
    previous->~Coefficient();
    auto* current = ::new (static_cast<void*>(bytes)) Coefficient{b};
    static_assert(asc::std::is_same_v<decltype(asc::std::launder(read_only)), const Coefficient*>);
    const bool same = asc::std::launder(previous) == current &&
                      asc::std::launder(observed) == current && asc::std::launder(inspected) == current;
    const int result = same ? asc::std::launder(read_only)->value : 0;
    current->~Coefficient();
    return result;
}
}

__global__ __vector__ void launder_tiles_simd(__gm__ int* input, __gm__ int* output, unsigned tiles)
{
    asc_init();
    const unsigned first = 8 * block_idx;
    if (first >= tiles) { return; }
    const unsigned count = tiles - first < 8 ? tiles - first : 8;
    __ubuf__ int pairs[16];
    __ubuf__ int results[8];
    asc_copy_gm2ub_align(pairs, input + 2 * first, 2 * count * sizeof(int));
    asc_sync_notify(PIPE_MTE2, PIPE_S, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_S, EVENT_ID0);

    for (unsigned i = 0; i < count; ++i) {
        results[i] = launder_tiles_simd_detail::process(pairs[2 * i], pairs[2 * i + 1]);
    }
    asc_sync_notify(PIPE_S, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_S, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm_align(output + first, results, count * sizeof(int));
    asc_sync();
}
```

### SIMT 编程：在同一存储中更新量化参数

先结束旧系数记录的生命周期，再在原存储构造替换记录。通过保存的指针调用 launder，在读取替换系数时保留 cv 限定。输入 [2,9,11,3] 输出 [9,3]。

每个 SIMT 线程处理一个分块，网格覆盖 tiles 个分块。 每个分块读取连续两个 int，所有局部记录均归该次调用所有。空输入只需传入 tiles = 0。

```cpp
#include <asc/std/new>
#include <asc/std/type_traits>
#include "simt_api/asc_simt.h"

namespace launder_tiles_simt_detail {
struct Coefficient { const int value; };

CANN_ASC_STL_SIMT_API int process(int a, int b)
{
    alignas(Coefficient) unsigned char bytes[sizeof(Coefficient)];
    auto* previous = ::new (static_cast<void*>(bytes)) Coefficient{a};
    const Coefficient* read_only = previous;
    volatile Coefficient* observed = previous;
    const volatile Coefficient* inspected = previous;
    previous->~Coefficient();
    auto* current = ::new (static_cast<void*>(bytes)) Coefficient{b};
    static_assert(asc::std::is_same_v<decltype(asc::std::launder(read_only)), const Coefficient*>);
    const bool same = asc::std::launder(previous) == current &&
                      asc::std::launder(observed) == current && asc::std::launder(inspected) == current;
    const int result = same ? asc::std::launder(read_only)->value : 0;
    current->~Coefficient();
    return result;
}
}

__global__ void launder_tiles_simt(const int* input, int* output, unsigned tiles)
{
    const unsigned tile = blockIdx.x * blockDim.x + threadIdx.x;
    if (tile < tiles) {
        output[tile] = launder_tiles_simt_detail::process(input[2 * tile], input[2 * tile + 1]);
    }
}
```

## 关联API

- [本头文件的接口列表](asc_std_new.md)
