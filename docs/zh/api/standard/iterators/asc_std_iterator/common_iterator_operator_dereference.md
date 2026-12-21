# asc::std::common_iterator::`operator*`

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

`asc::std::common_iterator::operator*`解引用当前迭代器或有值对象。

标准语义参考：[cppreference `iterator`](https://en.cppreference.com/w/cpp/header/iterator)。

## 函数原型

所属类型：[`asc::std::common_iterator`](common_iterator.md)。

### 原型1

```cpp
// common_iterator 类内声明节选。
constexpr decltype(auto) operator*();
```

### 原型2

```cpp
// common_iterator 类内声明节选。
template<class I2 = Iter, class = decltype(*declval<const I2&>())>
constexpr decltype(auto) operator*() const;
```

const形式展示C++17及Device选择形式；Host C++20用`requires`检查相同的const解引用表达式。

## 参数说明

### 原型1的参数

无参数。

### 原型2的参数

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `I2` | 成员选择类型，默认为所属类的`Iter`；须满足本原型的表达式或遍历要求。 |

## 返回值说明

| 适用原型 | 返回值类型 | 含义 |
| --- | --- | --- |
| 原型1 | `decltype(auto)` | 返回当前迭代器、范围或字符串所指位置的元素引用或代理值。 |
| 原型2 | `decltype(auto)` | 返回当前迭代器、范围或字符串所指位置的元素引用或代理值。 |

## 约束说明

- 开启库断言时先检查当前保存的是迭代器。哨兵仍可作为比较对象。
- `Iter`与`Sent`是不同类型，须满足输入/输出迭代器与哨兵的配合要求；适配器保存其中一种状态。
- 解引用、箭头访问及自增只能作用于当前持有迭代器且操作有效的对象，不能作用于哨兵状态。
- 适配器不拥有底层范围；所指对象须在访问期间保持有效。

## 调用示例

### SIMD 编程：遍历具有独立哨兵的分块

计数迭代器跟踪四个样本，用哨兵判断结束。common_iterator 需要统一迭代器与哨兵表示时使用。使用解引用得到逻辑位置处的元素或写入目标。矢量核控制端累加各分块的结果。输入 [6,2,5,3,1,7,4,2] 输出 [14]。

启动一个矢量核，输入的 GM 首地址按 32 字节对齐。MTE2 每次搬运两条记录（8 个 int）到 UB，等待搬运结束后处理各记录。若最后只剩一条，直接读取它的四个元素。输出缓冲区至少有一个 int。

```cpp
#include <asc/std/iterator>
#include "c_api/asc_simd.h"

namespace common_iterator_operator_dereference_tile_simd_detail {
__aicore__ int tile_score(int (&row)[4])
{
    using Counted = asc::std::counted_iterator<int*>;
    using Common = asc::std::common_iterator<Counted, asc::std::default_sentinel_t>;
    Counted counted(row, 4);
    Common first(counted), last(asc::std::default_sentinel);
    const Common& read = first;
    return *read + *first;
}
}

__global__ __vector__ void common_iterator_operator_dereference_tile_simd(__gm__ int* input, __gm__ int* output, unsigned tiles)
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
            sum += common_iterator_operator_dereference_tile_simd_detail::tile_score(row);
        }
        asc_sync_notify(PIPE_S, PIPE_MTE2, EVENT_ID1);
        asc_sync_wait(PIPE_S, PIPE_MTE2, EVENT_ID1);
    }
    if (paired < tiles) {
        int row[4];
        for (unsigned j = 0; j < 4; ++j) { row[j] = input[4ULL * paired + j]; }
        sum += common_iterator_operator_dereference_tile_simd_detail::tile_score(row);
    }
    output[0] = sum;
    asc_sync();
}
```

### SIMT 编程：遍历具有独立哨兵的分块

计数迭代器跟踪四个样本，用哨兵判断结束。common_iterator 需要统一迭代器与哨兵表示时使用。使用解引用得到逻辑位置处的元素或写入目标。每个线程写出自己分块的结果。输入 [6,2,5,3,1,7,4,2] 输出 [12,2]。

网格覆盖 tiles 个分块，每个线程使用私有的四元素数组。 迭代器及其所引用的对象只在这次分块处理期间使用。

```cpp
#include <asc/std/iterator>
#include "simt_api/asc_simt.h"

namespace common_iterator_operator_dereference_tile_simt_detail {
CANN_ASC_STL_SIMT_API int tile_score(int (&row)[4])
{
    using Counted = asc::std::counted_iterator<int*>;
    using Common = asc::std::common_iterator<Counted, asc::std::default_sentinel_t>;
    Counted counted(row, 4);
    Common first(counted), last(asc::std::default_sentinel);
    const Common& read = first;
    return *read + *first;
}
}

__global__ void common_iterator_operator_dereference_tile_simt(const int* input, int* output, unsigned tiles)
{
    const unsigned tile = blockIdx.x * blockDim.x + threadIdx.x;
    if (tile < tiles) {
        int row[4];
        for (unsigned j = 0; j < 4; ++j) { row[j] = input[4ULL * tile + j]; }
        output[tile] = common_iterator_operator_dereference_tile_simt_detail::tile_score(row);
    }
}
```

## 关联API

- [`asc::std::common_iterator`](common_iterator.md)
- [本头文件的接口列表](asc_std_iterator.md)
