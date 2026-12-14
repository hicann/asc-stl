# asc::std::common_iterator::common_iterator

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

`asc::std::common_iterator::common_iterator`按本页所列构造形态初始化`common_iterator`对象。

标准语义参考：[cppreference `iterator`](https://en.cppreference.com/w/cpp/header/iterator)。

## 函数原型

所属类型：[`asc::std::common_iterator`](common_iterator.md)。

### 原型1

```cpp
// common_iterator 类内声明节选。
template<class I2 = Iter, enable_if_t<default_initializable<I2>, int> = 0>
constexpr common_iterator() noexcept(is_nothrow_default_constructible_v<Iter>);
```

### 原型2

```cpp
// common_iterator 类内声明节选。
constexpr common_iterator(Iter value) noexcept(is_nothrow_move_constructible_v<Iter>);
```

### 原型3

```cpp
// common_iterator 类内声明节选。
constexpr common_iterator(Sent value) noexcept(is_nothrow_move_constructible_v<Sent>);
```

### 原型4

```cpp
// common_iterator 类内声明节选。
CANN_ASC_STL_DETAIL_CONSTEXPR_CXX20 common_iterator(common_iterator&&) = default;
```

### 原型5

```cpp
// common_iterator 类内声明节选。
CANN_ASC_STL_DETAIL_CONSTEXPR_CXX20 common_iterator(const common_iterator&) = default;
```

### 原型6

```cpp
// common_iterator 类内声明节选。
template<class I2, class S2, enable_if_t<convertible_to<const I2&, Iter> && convertible_to<const S2&, Sent>, int> = 0>
constexpr common_iterator(const common_iterator<I2, S2>& other) noexcept(
    is_nothrow_constructible_v<Iter, const I2&> && is_nothrow_constructible_v<Sent, const S2&>);
```

默认构造和转换构造展示C++17及Device的选择形式；Host C++20使用等价的`requires`条件。`CANN_ASC_STL_DETAIL_CONSTEXPR_CXX20`在C++20及以上为`constexpr`，在C++17为空。

## 参数说明

| 模板参数 | 描述 |
| --- | --- |
| `I2` | 默认构造时默认为`Iter`；转换构造时为来源迭代器类型。 |
| `S2` | 转换来源的哨兵类型，须能转换构造为`Sent`。 |

| 函数参数 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入 | 迭代器或哨兵。构造后只保存相应的一种状态；底层范围须继续保持有效。 |
| `other` | 输入 | 转换来源的公共迭代器，按其当前保存的状态构造。 |

复制与移动构造的来源形参在声明中不具名，分别复制或移动保存的状态。

## 返回值说明

无返回值。

## 约束说明

- `Iter`与`Sent`是不同类型，须满足输入/输出迭代器与哨兵的配合要求；适配器保存其中一种状态。
- 解引用、箭头访问及自增只能作用于当前持有迭代器且操作有效的对象，不能作用于哨兵状态。
- 适配器不拥有底层范围；所指对象须在访问期间保持有效。

## 调用示例

### SIMD 编程：遍历具有独立哨兵的分块

计数迭代器跟踪四个样本，用哨兵判断结束。common_iterator 需要统一迭代器与哨兵表示时使用。矢量核控制端累加各分块的结果。输入 [6,2,5,3,1,7,4,2] 输出 [30]。

启动一个矢量核，输入的 GM 首地址按 32 字节对齐。MTE2 每次搬运两条记录（8 个 int）到 UB，等待搬运结束后处理各记录。若最后只剩一条，直接读取它的四个元素。输出缓冲区至少有一个 int。

```cpp
#include <asc/std/iterator>
#include <asc/std/utility>
#include "c_api/asc_simd.h"

namespace common_iterator_common_iterator_tile_simd_detail {
__aicore__ int tile_score(int (&row)[4])
{
    using Counted = asc::std::counted_iterator<int*>;
    using Common = asc::std::common_iterator<Counted, asc::std::default_sentinel_t>;
    Counted counted(row, 4);
    Common first(counted), last(asc::std::default_sentinel);
    Common empty{};
    Common copy(first);
    Common moved(asc::std::move(copy));
    using ConstIt = asc::std::counted_iterator<const int*>;
    asc::std::common_iterator<ConstIt, asc::std::default_sentinel_t> converted(first);
    if (empty != last || *moved != *converted) { return -1; }
    first = moved;
    int total = 0;
    while (first != last) { total += *first; ++first; }
    return total;
}
}

__global__ __vector__ void common_iterator_common_iterator_tile_simd(__gm__ int* input, __gm__ int* output, unsigned tiles)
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
            sum += common_iterator_common_iterator_tile_simd_detail::tile_score(row);
        }
        asc_sync_notify(PIPE_S, PIPE_MTE2, EVENT_ID1);
        asc_sync_wait(PIPE_S, PIPE_MTE2, EVENT_ID1);
    }
    if (paired < tiles) {
        int row[4];
        for (unsigned j = 0; j < 4; ++j) { row[j] = input[4ULL * paired + j]; }
        sum += common_iterator_common_iterator_tile_simd_detail::tile_score(row);
    }
    output[0] = sum;
    asc_sync();
}
```

### SIMT 编程：遍历具有独立哨兵的分块

计数迭代器跟踪四个样本，用哨兵判断结束。common_iterator 需要统一迭代器与哨兵表示时使用。每个线程写出自己分块的结果。输入 [6,2,5,3,1,7,4,2] 输出 [16,14]。

网格覆盖 tiles 个分块，每个线程使用私有的四元素数组。 迭代器及其所引用的对象只在这次分块处理期间使用。

```cpp
#include <asc/std/iterator>
#include <asc/std/utility>
#include "simt_api/asc_simt.h"

namespace common_iterator_common_iterator_tile_simt_detail {
CANN_ASC_STL_SIMT_API int tile_score(int (&row)[4])
{
    using Counted = asc::std::counted_iterator<int*>;
    using Common = asc::std::common_iterator<Counted, asc::std::default_sentinel_t>;
    Counted counted(row, 4);
    Common first(counted), last(asc::std::default_sentinel);
    Common empty{};
    Common copy(first);
    Common moved(asc::std::move(copy));
    using ConstIt = asc::std::counted_iterator<const int*>;
    asc::std::common_iterator<ConstIt, asc::std::default_sentinel_t> converted(first);
    if (empty != last || *moved != *converted) { return -1; }
    first = moved;
    int total = 0;
    while (first != last) { total += *first; ++first; }
    return total;
}
}

__global__ void common_iterator_common_iterator_tile_simt(const int* input, int* output, unsigned tiles)
{
    const unsigned tile = blockIdx.x * blockDim.x + threadIdx.x;
    if (tile < tiles) {
        int row[4];
        for (unsigned j = 0; j < 4; ++j) { row[j] = input[4ULL * tile + j]; }
        output[tile] = common_iterator_common_iterator_tile_simt_detail::tile_score(row);
    }
}
```

## 关联API

- [本头文件的接口列表](asc_std_iterator.md)
