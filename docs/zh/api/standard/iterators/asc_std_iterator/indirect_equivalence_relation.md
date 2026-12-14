# asc::std::indirect_equivalence_relation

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

`asc::std::indirect_equivalence_relation`判定类型或表达式是否满足`indirect_equivalence_relation`的要求。

C++17中提供同名`inline constexpr bool`变量模板；C++20及以上提供concept。两种形式均可用于`static_assert`，C++17还可与`enable_if`配合使用。受约束模板参数、`requires`及约束偏序仍需要C++20语言支持。

标准语义参考：[cppreference `iterator`](https://en.cppreference.com/w/cpp/header/iterator)。

## 声明

以下为定义节选；所引用的辅助约束由头文件提供。C++17变量模板与C++20 concept均可直接用于`static_assert`。

### C++20及以上

```cpp
namespace asc::std {
template <class F, class It1, class It2 = It1>
concept indirect_equivalence_relation = indirectly_readable<It1> && indirectly_readable<It2> && copy_constructible<F> &&
    equivalence_relation<F&, iter_value_t<It1>&, iter_value_t<It2>&> &&
    equivalence_relation<F&, iter_value_t<It1>&, iter_reference_t<It2>> &&
    equivalence_relation<F&, iter_reference_t<It1>, iter_value_t<It2>&> &&
    equivalence_relation<F&, iter_reference_t<It1>, iter_reference_t<It2>> &&
    equivalence_relation<F&, iter_common_reference_t<It1>, iter_common_reference_t<It2>>;
}
```

### C++17

```cpp
namespace asc::std {
template <class F, class It1, class It2 = It1>
inline constexpr bool indirect_equivalence_relation = __indirect_binary_predicate_impl<F, It1, It2, 1>;
}
```

## 约束说明

- 迭代器判定在C++17中作为布尔常量使用；编译期可检查的表达式条件之外，还须满足该迭代器类别的语义要求。

## 调用示例

### SIMD 编程：按迭代器能力处理分块

统计奇偶性相同的相邻样本对。矢量核控制端累加各分块的结果。输入 [6,2,5,3,1,7,4,2] 输出 [4]。

启动一个矢量核，输入的 GM 首地址按 32 字节对齐。MTE2 每次搬运两条记录（8 个 int）到 UB，等待搬运结束后处理各记录。若最后只剩一条，直接读取它的四个元素。输出缓冲区至少有一个 int。

```cpp
#include <asc/std/iterator>
#include "c_api/asc_simd.h"

namespace indirect_equivalence_relation_tile_simd_detail {
struct SameParity {
    __aicore__ bool operator()(int a, int b) const { return (a & 1) == (b & 1); }
};
template<class It>
__aicore__ int score(It first)
{
    static_assert(asc::std::indirect_equivalence_relation<SameParity, It, It>);
    SameParity fn;
    int result = 0;
    for (unsigned i = 1; i < 4; ++i) { result += fn(first[i - 1], first[i]); }
    return result;
}

__aicore__ int tile_score(int (&row)[4])
{
    return score(row);
}
}

__global__ __vector__ void indirect_equivalence_relation_tile_simd(__gm__ int* input, __gm__ int* output, unsigned tiles)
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
            sum += indirect_equivalence_relation_tile_simd_detail::tile_score(row);
        }
        asc_sync_notify(PIPE_S, PIPE_MTE2, EVENT_ID1);
        asc_sync_wait(PIPE_S, PIPE_MTE2, EVENT_ID1);
    }
    if (paired < tiles) {
        int row[4];
        for (unsigned j = 0; j < 4; ++j) { row[j] = input[4ULL * paired + j]; }
        sum += indirect_equivalence_relation_tile_simd_detail::tile_score(row);
    }
    output[0] = sum;
    asc_sync();
}
```

### SIMT 编程：按迭代器能力处理分块

统计奇偶性相同的相邻样本对。每个线程写出自己分块的结果。输入 [6,2,5,3,1,7,4,2] 输出 [2,2]。

网格覆盖 tiles 个分块，每个线程使用私有的四元素数组。 迭代器及其所引用的对象只在这次分块处理期间使用。

```cpp
#include <asc/std/iterator>
#include "simt_api/asc_simt.h"

namespace indirect_equivalence_relation_tile_simt_detail {
struct SameParity {
    CANN_ASC_STL_SIMT_API bool operator()(int a, int b) const { return (a & 1) == (b & 1); }
};
template<class It>
CANN_ASC_STL_SIMT_API int score(It first)
{
    static_assert(asc::std::indirect_equivalence_relation<SameParity, It, It>);
    SameParity fn;
    int result = 0;
    for (unsigned i = 1; i < 4; ++i) { result += fn(first[i - 1], first[i]); }
    return result;
}

CANN_ASC_STL_SIMT_API int tile_score(int (&row)[4])
{
    return score(row);
}
}

__global__ void indirect_equivalence_relation_tile_simt(const int* input, int* output, unsigned tiles)
{
    const unsigned tile = blockIdx.x * blockDim.x + threadIdx.x;
    if (tile < tiles) {
        int row[4];
        for (unsigned j = 0; j < 4; ++j) { row[j] = input[4ULL * tile + j]; }
        output[tile] = indirect_equivalence_relation_tile_simt_detail::tile_score(row);
    }
}
```

## 关联API

- [本头文件的接口列表](asc_std_iterator.md)
