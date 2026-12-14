# asc::std::iterator_traits::iterator_category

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

`asc::std::iterator_traits::iterator_category`标识迭代器的传统类别标签。

标准语义参考：[cppreference `iterator`](https://en.cppreference.com/w/cpp/header/iterator)。

## 声明

传统五成员特征分支从`Iter::iterator_category`取得类型；若所选特征分支不提供它，该成员不存在。

以下别名仅属于[`iterator_traits<T*>`](iterator_traits.md)的对象指针偏特化，不能推广到所有迭代器：

```cpp
// iterator_traits<T*> 的对象指针偏特化类内节选。
using iterator_category = random_access_iterator_tag;
```

## 约束说明

- 成员是否存在及其类型由所选特征分支决定；自定义迭代器应提供匹配的关联类型。

## 调用示例

### SIMD 编程：按迭代器能力处理分块

利用指针、差值、引用和值类型读取分块首尾两个样本。矢量核控制端累加各分块的结果。输入 [6,2,5,3,1,7,4,2] 输出 [12]。

启动一个矢量核，输入的 GM 首地址按 32 字节对齐。MTE2 每次搬运两条记录（8 个 int）到 UB，等待搬运结束后处理各记录。若最后只剩一条，直接读取它的四个元素。输出缓冲区至少有一个 int。

```cpp
#include <asc/std/iterator>
#include "c_api/asc_simd.h"
#include <asc/std/type_traits>

namespace iterator_traits_iterator_category_tile_simd_detail {
struct StridedCursor {
    using difference_type = short;
    using value_type = int;
    using pointer = int*;
    using reference = int&;
    using iterator_category = asc::std::input_iterator_tag;
};

__aicore__ int tile_score(int (&row)[4])
{
    using Strided = asc::std::iterator_traits<StridedCursor>;
    static_assert(asc::std::is_same_v<Strided::difference_type, short>);
    static_assert(asc::std::is_same_v<Strided::iterator_category, asc::std::input_iterator_tag>);
    using Info = asc::std::iterator_traits<int*>;
    static_assert(asc::std::is_same_v<Info::iterator_category, asc::std::random_access_iterator_tag>);
    Info::pointer first = row;
    Info::difference_type count = 4;
    Info::reference left = *first;
    Info::value_type right = first[count - 1];
    return left + right;
}
}

__global__ __vector__ void iterator_traits_iterator_category_tile_simd(__gm__ int* input, __gm__ int* output, unsigned tiles)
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
            sum += iterator_traits_iterator_category_tile_simd_detail::tile_score(row);
        }
        asc_sync_notify(PIPE_S, PIPE_MTE2, EVENT_ID1);
        asc_sync_wait(PIPE_S, PIPE_MTE2, EVENT_ID1);
    }
    if (paired < tiles) {
        int row[4];
        for (unsigned j = 0; j < 4; ++j) { row[j] = input[4ULL * paired + j]; }
        sum += iterator_traits_iterator_category_tile_simd_detail::tile_score(row);
    }
    output[0] = sum;
    asc_sync();
}
```

### SIMT 编程：按迭代器能力处理分块

利用指针、差值、引用和值类型读取分块首尾两个样本。每个线程写出自己分块的结果。输入 [6,2,5,3,1,7,4,2] 输出 [9,3]。

网格覆盖 tiles 个分块，每个线程使用私有的四元素数组。 迭代器及其所引用的对象只在这次分块处理期间使用。

```cpp
#include <asc/std/iterator>
#include <asc/std/type_traits>
#include "simt_api/asc_simt.h"

namespace iterator_traits_iterator_category_tile_simt_detail {
struct StridedCursor {
    using difference_type = short;
    using value_type = int;
    using pointer = int*;
    using reference = int&;
    using iterator_category = asc::std::input_iterator_tag;
};

CANN_ASC_STL_SIMT_API int tile_score(int (&row)[4])
{
    using Strided = asc::std::iterator_traits<StridedCursor>;
    static_assert(asc::std::is_same_v<Strided::difference_type, short>);
    static_assert(asc::std::is_same_v<Strided::iterator_category, asc::std::input_iterator_tag>);
    using Info = asc::std::iterator_traits<int*>;
    static_assert(asc::std::is_same_v<Info::iterator_category, asc::std::random_access_iterator_tag>);
    Info::pointer first = row;
    Info::difference_type count = 4;
    Info::reference left = *first;
    Info::value_type right = first[count - 1];
    return left + right;
}
}

__global__ void iterator_traits_iterator_category_tile_simt(const int* input, int* output, unsigned tiles)
{
    const unsigned tile = blockIdx.x * blockDim.x + threadIdx.x;
    if (tile < tiles) {
        int row[4];
        for (unsigned j = 0; j < 4; ++j) { row[j] = input[4ULL * tile + j]; }
        output[tile] = iterator_traits_iterator_category_tile_simt_detail::tile_score(row);
    }
}
```

## 关联API

- [`asc::std::iterator_traits`](iterator_traits.md)
- [本头文件的接口列表](asc_std_iterator.md)
