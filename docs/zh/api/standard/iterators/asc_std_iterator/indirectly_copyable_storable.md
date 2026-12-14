# asc::std::indirectly_copyable_storable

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

头文件路径为：`<asc/std/iterator>`。

`asc::std::indirectly_copyable_storable`判定类型或表达式是否满足`indirectly_copyable_storable`的要求。

C++17中提供同名`inline constexpr bool`变量模板；C++20及以上提供concept。两种形式均可用于`static_assert`，C++17还可与`enable_if`配合使用。受约束模板参数、`requires`及约束偏序仍需要C++20语言支持。

标准语义参考：[cppreference `iterator`](https://en.cppreference.com/w/cpp/header/iterator)。

## 声明

以下为定义节选；所引用的辅助约束由头文件提供。C++17变量模板与C++20 concept均可直接用于`static_assert`。

### C++20及以上

```cpp
namespace asc::std {
template <class In, class Out>
concept indirectly_copyable_storable = indirectly_copyable<In, Out> && indirectly_writable<Out, iter_value_t<In>&> &&
    indirectly_writable<Out, const iter_value_t<In>&> && indirectly_writable<Out, iter_value_t<In>&&> &&
    indirectly_writable<Out, const iter_value_t<In>&&> && copyable<iter_value_t<In>> &&
    constructible_from<iter_value_t<In>, iter_reference_t<In>> &&
    assignable_from<iter_value_t<In>&, iter_reference_t<In>>;
}
```

### C++17

```cpp
namespace asc::std {
template <class In, class Out>
inline constexpr bool indirectly_copyable_storable = __indirectly_copyable_storable_impl<In, Out>;
}
```

## 约束说明

- 迭代器判定在C++17中作为布尔常量使用；编译期可检查的表达式条件之外，还须满足该迭代器类别的语义要求。

## 调用示例

### SIMD 编程：按迭代器能力处理分块

按声明的读写约束将中间两个样本移入独立暂存区，然后汇总。矢量核控制端累加各分块的结果。输入 [6,2,5,3,1,7,4,2] 输出 [18]。

启动一个矢量核，输入的 GM 首地址按 32 字节对齐。MTE2 每次搬运两条记录（8 个 int）到 UB，等待搬运结束后处理各记录。若最后只剩一条，直接读取它的四个元素。输出缓冲区至少有一个 int。

```cpp
#include <asc/std/iterator>
#include "c_api/asc_simd.h"

namespace indirectly_copyable_storable_tile_simd_detail {
template<class In, class Out>
__aicore__ void stage(In first, In last, Out target)
{
    static_assert(asc::std::indirectly_copyable_storable<In, Out>);
    while (first != last) {
        *target++ = *first;
        ++first;
    }
}

__aicore__ int tile_score(int (&row)[4])
{
    int staged[2]{};
    stage(row + 1, row + 3, staged);
    return staged[0] + staged[1];
}
}

__global__ __vector__ void indirectly_copyable_storable_tile_simd(__gm__ int* input, __gm__ int* output, unsigned tiles)
{
    asc_init();
    __ubuf__ int staged[8];
    int sum = 0;
    const unsigned paired = tiles - tiles % 2;
    for (unsigned tile = 0; tile < paired; tile += 2) {
        asc_copy_gm2ub(staged, input + 4ULL * tile, sizeof(staged));
        asc_sync_notify(PIPE_MTE2, PIPE_S, EVENT_ID0);
        asc_sync_wait(PIPE_MTE2, PIPE_S, EVENT_ID0);
        for (unsigned half = 0; half < 2; ++half) {
            int row[4];
            for (unsigned j = 0; j < 4; ++j) { row[j] = staged[4 * half + j]; }
            sum += indirectly_copyable_storable_tile_simd_detail::tile_score(row);
        }
        asc_sync_notify(PIPE_S, PIPE_MTE2, EVENT_ID1);
        asc_sync_wait(PIPE_S, PIPE_MTE2, EVENT_ID1);
    }
    if (paired < tiles) {
        int row[4];
        for (unsigned j = 0; j < 4; ++j) { row[j] = input[4ULL * paired + j]; }
        sum += indirectly_copyable_storable_tile_simd_detail::tile_score(row);
    }
    output[0] = sum;
    asc_sync();
}
```

### SIMT 编程：按迭代器能力处理分块

按声明的读写约束将中间两个样本移入独立暂存区，然后汇总。每个线程写出自己分块的结果。输入 [6,2,5,3,1,7,4,2] 输出 [7,11]。

网格覆盖 tiles 个分块，每个线程使用私有的四元素数组。 迭代器及其所引用的对象只在这次分块处理期间使用。

```cpp
#include <asc/std/iterator>
#include "simt_api/asc_simt.h"

namespace indirectly_copyable_storable_tile_simt_detail {
template<class In, class Out>
CANN_ASC_STL_SIMT_API void stage(In first, In last, Out target)
{
    static_assert(asc::std::indirectly_copyable_storable<In, Out>);
    while (first != last) {
        *target++ = *first;
        ++first;
    }
}

CANN_ASC_STL_SIMT_API int tile_score(int (&row)[4])
{
    int staged[2]{};
    stage(row + 1, row + 3, staged);
    return staged[0] + staged[1];
}
}

__global__ void indirectly_copyable_storable_tile_simt(const int* input, int* output, unsigned tiles)
{
    const unsigned tile = blockIdx.x * blockDim.x + threadIdx.x;
    if (tile < tiles) {
        int row[4];
        for (unsigned j = 0; j < 4; ++j) { row[j] = input[4ULL * tile + j]; }
        output[tile] = indirectly_copyable_storable_tile_simt_detail::tile_score(row);
    }
}
```

## 关联API

- [本头文件的接口列表](asc_std_iterator.md)
