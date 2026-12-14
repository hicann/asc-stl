# asc::std::reverse_iterator::`operator--`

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

`asc::std::reverse_iterator::operator--`把当前迭代器或计数值后退一步。

标准语义参考：[cppreference `iterator`](https://en.cppreference.com/w/cpp/header/iterator)。

## 函数原型

所属类型：[`asc::std::reverse_iterator`](reverse_iterator.md)。

### 原型1

```cpp
// asc::std::reverse_iterator 类内的声明节选；模板形参和其他成员由所属类提供。
constexpr reverse_iterator<Iter>& operator--();
```

### 原型2

```cpp
// asc::std::reverse_iterator 类内的声明节选；模板形参和其他成员由所属类提供。
constexpr reverse_iterator<Iter> operator--(int unused);
```

## 参数说明

### 原型1的参数

无参数。

### 原型2的参数

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `unused` | 输入 | 用于区分后置自增或后置自减形式的占位参数；调用时写作整数0。 |

## 返回值说明

前置形式返回操作完成后当前适配器的引用；后置形式按值返回操作之前的适配器副本。反向迭代器的自增使底层位置后退，自减使底层位置前进。

## 约束说明

- 底层迭代器须支持双向遍历；随机访问成员还要求底层支持对应位移或下标运算。
- 反向迭代器访问`base()`之前的元素，解引用或箭头访问要求该前一位置有效。
- 适配器不拥有底层范围；返回引用或指针的寿命受底层对象约束。

## 调用示例

### SIMD 编程：反向读取分块样本

读取分块的两个逻辑位置，按 1 和 2 加权组合。反向首项对应底层尾指针之前的元素。后置自减保留旧位置，前置自减移动至更早的逻辑位置。矢量核控制端累加各分块的结果。输入 [6,2,5,3,1,7,4,2] 输出 [23]。

启动一个矢量核，输入的 GM 首地址按 32 字节对齐。MTE2 每次搬运两条记录（8 个 int）到 UB，等待搬运结束后处理各记录。若最后只剩一条，直接读取它的四个元素。输出缓冲区至少有一个 int。

```cpp
#include <asc/std/iterator>
#include "c_api/asc_simd.h"

namespace reverse_iterator_operator_decrement_tile_simd_detail {
__aicore__ int tile_score(int (&row)[4])
{
    using Cursor = asc::std::reverse_iterator<int*>;
    Cursor first = asc::std::reverse_iterator<int*>(row + 4);
    auto cursor = first + 2;
    auto previous = cursor--;
    --cursor;
    return *cursor + 2 * (*previous);
}
}

__global__ __vector__ void reverse_iterator_operator_decrement_tile_simd(__gm__ int* input, __gm__ int* output, unsigned tiles)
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
            sum += reverse_iterator_operator_decrement_tile_simd_detail::tile_score(row);
        }
        asc_sync_notify(PIPE_S, PIPE_MTE2, EVENT_ID1);
        asc_sync_wait(PIPE_S, PIPE_MTE2, EVENT_ID1);
    }
    if (paired < tiles) {
        int row[4];
        for (unsigned j = 0; j < 4; ++j) { row[j] = input[4ULL * paired + j]; }
        sum += reverse_iterator_operator_decrement_tile_simd_detail::tile_score(row);
    }
    output[0] = sum;
    asc_sync();
}
```

### SIMT 编程：反向读取分块样本

读取分块的两个逻辑位置，按 1 和 2 加权组合。反向首项对应底层尾指针之前的元素。后置自减保留旧位置，前置自减移动至更早的逻辑位置。每个线程写出自己分块的结果。输入 [6,2,5,3,1,7,4,2] 输出 [7,16]。

网格覆盖 tiles 个分块，每个线程使用私有的四元素数组。 迭代器及其所引用的对象只在这次分块处理期间使用。

```cpp
#include <asc/std/iterator>
#include "simt_api/asc_simt.h"

namespace reverse_iterator_operator_decrement_tile_simt_detail {
CANN_ASC_STL_SIMT_API int tile_score(int (&row)[4])
{
    using Cursor = asc::std::reverse_iterator<int*>;
    Cursor first = asc::std::reverse_iterator<int*>(row + 4);
    auto cursor = first + 2;
    auto previous = cursor--;
    --cursor;
    return *cursor + 2 * (*previous);
}
}

__global__ void reverse_iterator_operator_decrement_tile_simt(const int* input, int* output, unsigned tiles)
{
    const unsigned tile = blockIdx.x * blockDim.x + threadIdx.x;
    if (tile < tiles) {
        int row[4];
        for (unsigned j = 0; j < 4; ++j) { row[j] = input[4ULL * tile + j]; }
        output[tile] = reverse_iterator_operator_decrement_tile_simt_detail::tile_score(row);
    }
}
```

## 关联API

- [`asc::std::reverse_iterator`](reverse_iterator.md)
- [本头文件的接口列表](asc_std_iterator.md)
