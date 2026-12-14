# asc::std::rbegin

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

`asc::std::rbegin`取得逆序范围起始迭代器。

标准语义参考：[cppreference `iterator`](https://en.cppreference.com/w/cpp/header/iterator)。

## 函数原型

### 原型1

```cpp
namespace asc::std {
template<class C> constexpr auto rbegin(C& c) noexcept(noexcept(c.rbegin())) -> decltype(c.rbegin());
} // namespace asc::std
```

### 原型2

```cpp
namespace asc::std {
template<class C> constexpr auto rbegin(const C& c) noexcept(noexcept(c.rbegin())) -> decltype(c.rbegin());
} // namespace asc::std
```

### 原型3

```cpp
namespace asc::std {
template<class T, asc::std::size_t N> constexpr asc::std::reverse_iterator<T*> rbegin(T (&array)[N]) noexcept;
} // namespace asc::std
```

## 参数说明

### 原型1的参数

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `C` | 被查询数组或容器的类型，须提供对应的范围访问操作。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `c` | 输入/输出 | 提供“取得逆序范围起始迭代器”使用的对象引用；被引用对象须在调用期间有效。 |

### 原型2的参数

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `C` | 被查询数组或容器的类型，须提供对应的范围访问操作。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `c` | 输入 | 提供“取得逆序范围起始迭代器”使用的对象引用；被引用对象须在调用期间有效。 |

### 原型3的参数

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `T` | 内建数组的元素类型。 |
| `N` | 表示元素数量、维度、位宽或索引的类型或编译期值，具体由声明确定。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `array` | 输入/输出 | 提供“取得逆序范围起始迭代器”使用的对象引用；被引用对象须在调用期间有效。 |

## 返回值说明

| 适用原型 | 返回值类型 | 含义 |
| --- | --- | --- |
| 原型1 | `decltype(c.rbegin())` | 返回逆序范围起始迭代器。 |
| 原型2 | `decltype(c.rbegin())` | 返回逆序范围起始迭代器。 |
| 原型3 | `asc::std::reverse_iterator<T*>` | 返回逆序范围起始迭代器。 |

## 约束说明

- 支持非I/O范围、数组和用户容器。

## 调用示例

### SIMD 编程：定位分块边界

同一分块分别通过内置数组、容器及其常量视图访问。所有读取均位于有效区间内。矢量核控制端累加各分块的结果。输入 [6,2,5,3,1,7,4,2] 输出 [5]。

启动一个矢量核，输入的 GM 首地址按 32 字节对齐。MTE2 每次搬运两条记录（8 个 int）到 UB，等待搬运结束后处理各记录。若最后只剩一条，直接读取它的四个元素。输出缓冲区至少有一个 int。

```cpp
#include <asc/std/iterator>
#include "c_api/asc_simd.h"
#include <asc/std/array>

namespace rbegin_tile_simd_detail {
__aicore__ int tile_score(int (&row)[4])
{
    asc::std::array<int, 4> tile{{row[0], row[1], row[2], row[3]}};
    const auto& view = tile;
    const auto raw = asc::std::rbegin(row);
    const auto live = asc::std::rbegin(tile);
    const auto read = asc::std::rbegin(view);
    return *raw == *live ? *read : -1;
}
}

__global__ __vector__ void rbegin_tile_simd(__gm__ int* input, __gm__ int* output, unsigned tiles)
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
            sum += rbegin_tile_simd_detail::tile_score(row);
        }
        asc_sync_notify(PIPE_S, PIPE_MTE2, EVENT_ID1);
        asc_sync_wait(PIPE_S, PIPE_MTE2, EVENT_ID1);
    }
    if (paired < tiles) {
        int row[4];
        for (unsigned j = 0; j < 4; ++j) { row[j] = input[4ULL * paired + j]; }
        sum += rbegin_tile_simd_detail::tile_score(row);
    }
    output[0] = sum;
    asc_sync();
}
```

### SIMT 编程：定位分块边界

同一分块分别通过内置数组、容器及其常量视图访问。所有读取均位于有效区间内。每个线程写出自己分块的结果。输入 [6,2,5,3,1,7,4,2] 输出 [3,2]。

网格覆盖 tiles 个分块，每个线程使用私有的四元素数组。 迭代器及其所引用的对象只在这次分块处理期间使用。

```cpp
#include <asc/std/iterator>
#include <asc/std/array>
#include "simt_api/asc_simt.h"

namespace rbegin_tile_simt_detail {
CANN_ASC_STL_SIMT_API int tile_score(int (&row)[4])
{
    asc::std::array<int, 4> tile{{row[0], row[1], row[2], row[3]}};
    const auto& view = tile;
    const auto raw = asc::std::rbegin(row);
    const auto live = asc::std::rbegin(tile);
    const auto read = asc::std::rbegin(view);
    return *raw == *live ? *read : -1;
}
}

__global__ void rbegin_tile_simt(const int* input, int* output, unsigned tiles)
{
    const unsigned tile = blockIdx.x * blockDim.x + threadIdx.x;
    if (tile < tiles) {
        int row[4];
        for (unsigned j = 0; j < 4; ++j) { row[j] = input[4ULL * tile + j]; }
        output[tile] = rbegin_tile_simt_detail::tile_score(row);
    }
}
```

## 关联API

- [本头文件的接口列表](asc_std_iterator.md)
