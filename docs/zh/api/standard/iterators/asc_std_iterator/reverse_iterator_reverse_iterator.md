# asc::std::reverse_iterator::reverse_iterator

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

`asc::std::reverse_iterator::reverse_iterator`按本页所列构造形态初始化`reverse_iterator`对象。

标准语义参考：[cppreference `iterator`](https://en.cppreference.com/w/cpp/header/iterator)。

## 函数原型

所属类型：[`asc::std::reverse_iterator`](reverse_iterator.md)。

### 原型1

```cpp
// reverse_iterator 类内声明节选。
constexpr explicit reverse_iterator(Iter value) noexcept(is_nothrow_copy_constructible_v<Iter>);
```

### 原型2

```cpp
// reverse_iterator 类内声明节选。
template<class It = Iter, enable_if_t<is_default_constructible_v<It>, int> = 0>
constexpr reverse_iterator() noexcept(is_nothrow_default_constructible_v<It>);
```

### 原型3

```cpp
// reverse_iterator 类内声明节选。
template<class Other, enable_if_t<!is_same_v<Other, Iter> && is_convertible_v<const Other&, Iter>, int> = 0>
constexpr reverse_iterator(const reverse_iterator<Other>& other)
    noexcept(noexcept(Iter(declval<const Other&>())));
```

转换构造的异常条件使用公开表达式等价表示底层转换是否抛出异常。

## 参数说明

| 模板参数 | 描述 |
| --- | --- |
| `It` | 默认构造的选择类型，默认为所属类的`Iter`，须可默认构造。 |
| `Other` | 转换来源适配器的底层迭代器类型，须满足原型的转换条件。 |

| 函数参数 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入 | 包装的底层迭代器；保存的迭代器须在后续操作中保持有效。 |
| `other` | 输入 | 转换来源适配器，从其底层迭代器构造本对象。 |

## 返回值说明

无返回值。

## 约束说明

- 底层迭代器须支持双向遍历；随机访问成员还要求底层支持对应位移或下标运算。
- 反向迭代器访问`base()`之前的元素，解引用或箭头访问要求该前一位置有效。
- 适配器不拥有底层范围；返回引用或指针的寿命受底层对象约束。

## 调用示例

### SIMD 编程：反向读取分块样本

读取分块的两个逻辑位置，按 1 和 2 加权组合。反向首项对应底层尾指针之前的元素。矢量核控制端累加各分块的结果。输入 [6,2,5,3,1,7,4,2] 输出 [23]。

启动一个矢量核，输入的 GM 首地址按 32 字节对齐。MTE2 每次搬运两条记录（8 个 int）到 UB，等待搬运结束后处理各记录。若最后只剩一条，直接读取它的四个元素。输出缓冲区至少有一个 int。

```cpp
#include <asc/std/iterator>
#include "c_api/asc_simd.h"
#include <asc/std/type_traits>

namespace reverse_iterator_reverse_iterator_tile_simd_detail {
__aicore__ int tile_score(int (&row)[4])
{
    using Cursor = asc::std::reverse_iterator<int*>;
    Cursor first = asc::std::reverse_iterator<int*>(row + 4);
    static_assert(!asc::std::is_convertible_v<int*, Cursor>);
    Cursor empty{};
    empty = first;
    asc::std::reverse_iterator<const int*> view(empty);
    return *view + 2 * view[1];
}
}

__global__ __vector__ void reverse_iterator_reverse_iterator_tile_simd(__gm__ int* input, __gm__ int* output, unsigned tiles)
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
            sum += reverse_iterator_reverse_iterator_tile_simd_detail::tile_score(row);
        }
        asc_sync_notify(PIPE_S, PIPE_MTE2, EVENT_ID1);
        asc_sync_wait(PIPE_S, PIPE_MTE2, EVENT_ID1);
    }
    if (paired < tiles) {
        int row[4];
        for (unsigned j = 0; j < 4; ++j) { row[j] = input[4ULL * paired + j]; }
        sum += reverse_iterator_reverse_iterator_tile_simd_detail::tile_score(row);
    }
    output[0] = sum;
    asc_sync();
}
```

### SIMT 编程：反向读取分块样本

读取分块的两个逻辑位置，按 1 和 2 加权组合。反向首项对应底层尾指针之前的元素。每个线程写出自己分块的结果。输入 [6,2,5,3,1,7,4,2] 输出 [13,10]。

网格覆盖 tiles 个分块，每个线程使用私有的四元素数组。 迭代器及其所引用的对象只在这次分块处理期间使用。

```cpp
#include <asc/std/iterator>
#include <asc/std/type_traits>
#include "simt_api/asc_simt.h"

namespace reverse_iterator_reverse_iterator_tile_simt_detail {
CANN_ASC_STL_SIMT_API int tile_score(int (&row)[4])
{
    using Cursor = asc::std::reverse_iterator<int*>;
    Cursor first = asc::std::reverse_iterator<int*>(row + 4);
    static_assert(!asc::std::is_convertible_v<int*, Cursor>);
    Cursor empty{};
    empty = first;
    asc::std::reverse_iterator<const int*> view(empty);
    return *view + 2 * view[1];
}
}

__global__ void reverse_iterator_reverse_iterator_tile_simt(const int* input, int* output, unsigned tiles)
{
    const unsigned tile = blockIdx.x * blockDim.x + threadIdx.x;
    if (tile < tiles) {
        int row[4];
        for (unsigned j = 0; j < 4; ++j) { row[j] = input[4ULL * tile + j]; }
        output[tile] = reverse_iterator_reverse_iterator_tile_simt_detail::tile_score(row);
    }
}
```

## 关联API

- [本头文件的接口列表](asc_std_iterator.md)
