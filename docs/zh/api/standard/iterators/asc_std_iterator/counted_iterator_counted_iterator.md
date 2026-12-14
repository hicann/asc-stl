# asc::std::counted_iterator::counted_iterator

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

`asc::std::counted_iterator::counted_iterator`按本页所列构造形态初始化`counted_iterator`对象。

标准语义参考：[cppreference `iterator`](https://en.cppreference.com/w/cpp/header/iterator)。

## 函数原型

所属类型：[`asc::std::counted_iterator`](counted_iterator.md)。

### 原型1

```cpp
// counted_iterator 类内声明节选。
template<class I2 = Iter, enable_if_t<is_default_constructible_v<I2>, int> = 0>
constexpr counted_iterator();
```

### 原型2

```cpp
// counted_iterator 类内声明节选。
constexpr counted_iterator(Iter value, difference_type count) noexcept(is_nothrow_move_constructible_v<Iter>);
```

### 原型3

```cpp
// counted_iterator 类内声明节选。
template<class I2, enable_if_t<is_convertible_v<const I2&, Iter>, int> = 0>
constexpr counted_iterator(const counted_iterator<I2>& other) noexcept(is_nothrow_constructible_v<Iter, const I2&>);
```

以上为C++17及Device选择形式；Host C++20用`requires`表达对应条件，默认构造为defaulted。

## 参数说明

| 模板参数 | 描述 |
| --- | --- |
| `I2` | 默认构造的选择参数默认为`Iter`；转换构造时为来源底层迭代器类型。 |

| 函数参数 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入 | 当前底层迭代器；从该位置开始须有`count`个有效元素。 |
| `count` | 输入 | 剩余元素数量，须为非负值；0表示空计数范围。 |
| `other` | 输入 | 转换来源的计数迭代器，同时复制其当前位置和剩余计数。 |

## 返回值说明

无返回值。

## 约束说明

- `Iter`须满足本操作要求的遍历能力；适配器不拥有底层范围。
- `count()`表示从当前位置开始剩余的元素数量；解引用及自增要求剩余数量大于0。
- 位移后的底层位置及对应计数须有效，不得越过实际有效范围。

## 调用示例

### SIMD 编程：在有效长度内读取分块样本

读取分块的两个逻辑位置，按 1 和 2 加权组合。剩余数量为零时停止访问。矢量核控制端累加各分块的结果。输入 [6,2,5,3,1,7,4,2] 输出 [25]。

启动一个矢量核，输入的 GM 首地址按 32 字节对齐。MTE2 每次搬运两条记录（8 个 int）到 UB，等待搬运结束后处理各记录。若最后只剩一条，直接读取它的四个元素。输出缓冲区至少有一个 int。

```cpp
#include <asc/std/iterator>
#include "c_api/asc_simd.h"
#include <asc/std/type_traits>

namespace counted_iterator_counted_iterator_tile_simd_detail {
__aicore__ int tile_score(int (&row)[4])
{
    using Cursor = asc::std::counted_iterator<int*>;
    Cursor first = asc::std::counted_iterator<int*>(row + 0, 4);
    static_assert(!asc::std::is_convertible_v<int*, Cursor>);
    Cursor empty{};
    empty = first;
    asc::std::counted_iterator<const int*> view(empty);
    return *view + 2 * view[1];
}
}

__global__ __vector__ void counted_iterator_counted_iterator_tile_simd(__gm__ int* input, __gm__ int* output, unsigned tiles)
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
            sum += counted_iterator_counted_iterator_tile_simd_detail::tile_score(row);
        }
        asc_sync_notify(PIPE_S, PIPE_MTE2, EVENT_ID1);
        asc_sync_wait(PIPE_S, PIPE_MTE2, EVENT_ID1);
    }
    if (paired < tiles) {
        int row[4];
        for (unsigned j = 0; j < 4; ++j) { row[j] = input[4ULL * paired + j]; }
        sum += counted_iterator_counted_iterator_tile_simd_detail::tile_score(row);
    }
    output[0] = sum;
    asc_sync();
}
```

### SIMT 编程：在有效长度内读取分块样本

读取分块的两个逻辑位置，按 1 和 2 加权组合。剩余数量为零时停止访问。每个线程写出自己分块的结果。输入 [6,2,5,3,1,7,4,2] 输出 [10,15]。

网格覆盖 tiles 个分块，每个线程使用私有的四元素数组。 迭代器及其所引用的对象只在这次分块处理期间使用。

```cpp
#include <asc/std/iterator>
#include <asc/std/type_traits>
#include "simt_api/asc_simt.h"

namespace counted_iterator_counted_iterator_tile_simt_detail {
CANN_ASC_STL_SIMT_API int tile_score(int (&row)[4])
{
    using Cursor = asc::std::counted_iterator<int*>;
    Cursor first = asc::std::counted_iterator<int*>(row + 0, 4);
    static_assert(!asc::std::is_convertible_v<int*, Cursor>);
    Cursor empty{};
    empty = first;
    asc::std::counted_iterator<const int*> view(empty);
    return *view + 2 * view[1];
}
}

__global__ void counted_iterator_counted_iterator_tile_simt(const int* input, int* output, unsigned tiles)
{
    const unsigned tile = blockIdx.x * blockDim.x + threadIdx.x;
    if (tile < tiles) {
        int row[4];
        for (unsigned j = 0; j < 4; ++j) { row[j] = input[4ULL * tile + j]; }
        output[tile] = counted_iterator_counted_iterator_tile_simt_detail::tile_score(row);
    }
}
```

## 关联API

- [本头文件的接口列表](asc_std_iterator.md)
