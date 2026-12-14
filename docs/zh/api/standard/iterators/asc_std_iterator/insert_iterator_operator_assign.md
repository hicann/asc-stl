# asc::std::insert_iterator::`operator=`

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

`asc::std::insert_iterator::operator=`按所选赋值重载更新对象，并返回规定的结果。

标准语义参考：[cppreference `iterator`](https://en.cppreference.com/w/cpp/header/iterator)。

## 函数原型

所属类型：[`asc::std::insert_iterator`](insert_iterator.md)。

### 原型1

```cpp
// asc::std::insert_iterator 类内的声明节选；模板形参和其他成员由所属类提供。
constexpr insert_iterator<Container>& operator=(const typename Container::value_type& value);
```

### 原型2

```cpp
// asc::std::insert_iterator 类内的声明节选；模板形参和其他成员由所属类提供。
constexpr insert_iterator<Container>& operator=(typename Container::value_type&& value);
```

## 参数说明

### 原型1的参数

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入 | 待插入到容器当前插入位置的元素值；调用`container->insert(iter, value)`复制插入，并将保存位置更新为返回位置的后一位置。 |

### 原型2的参数

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入/输出 | 待插入到容器当前插入位置的元素值；调用`container->insert(iter, asc::std::move(value))`移动插入，并将保存位置更新为返回位置的后一位置；值的移动后状态遵守其类型约定。 |

## 返回值说明

| 适用原型 | 返回值类型 | 含义 |
| --- | --- | --- |
| 原型1 | `insert_iterator<Container> &` | 返回更新后的当前对象引用，可继续进行赋值或复合操作。 |
| 原型2 | `insert_iterator<Container> &` | 返回更新后的当前对象引用，可继续进行赋值或复合操作。 |

## 约束说明

- 目标容器须支持对应的`insert(position, value)`操作；插入迭代器保存容器地址，不拥有容器。
- 容器须在适配器使用期间有效；插入操作还须遵守目标容器自身的迭代器失效规则。

## 调用示例

### SIMD 编程：收集有效分块

调用方 Packet 的 insert 是设备可调用成员。筛选值至少为 4 的分块，最多写四项，按结果位置加权求和。适配器保留筛选顺序。复制、转换或元素赋值通过本页的赋值运算完成。矢量核控制端累加各分块的结果。输入 [6,2,5,3,1,7,4,2] 输出 [31]。

启动一个矢量核，输入的 GM 首地址按 32 字节对齐。MTE2 每次搬运两条记录（8 个 int）到 UB，等待搬运结束后处理各记录。若最后只剩一条，直接读取它的四个元素。输出缓冲区至少有一个 int。

```cpp
#include <asc/std/iterator>
#include "c_api/asc_simd.h"

namespace insert_iterator_operator_assign_tile_simd_detail {
struct Packet {
    using value_type = int;
    using iterator = int*;
    int values[4]{};
    int used = 0;
    __aicore__ int* begin() { return values; }
    __aicore__ int* end() { return values + used; }
    __aicore__ iterator insert(iterator pos, int value)
    {
        const auto index = pos - values;
        for (int i = used; i > index; --i) { values[i] = values[i - 1]; }
        values[index] = value;
        ++used;
        return values + index;
    }
};

__aicore__ int tile_score(int (&row)[4])
{
    using Writer = asc::std::insert_iterator<Packet>;
    Packet packet{};
    Writer out(packet, packet.begin());
    for (unsigned i = 0; i < 4; ++i) {
        if (row[i] >= 4) {
            if (i % 2 == 0) { out = static_cast<const int&>(row[i]); }
            else { out = int(row[i]); }
        }
    }
    int checksum = 0;
    for (int i = 0; i < packet.used; ++i) {
        checksum += (i + 1) * packet.values[i];
    }
    return checksum;
}
}

__global__ __vector__ void insert_iterator_operator_assign_tile_simd(__gm__ int* input, __gm__ int* output, unsigned tiles)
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
            sum += insert_iterator_operator_assign_tile_simd_detail::tile_score(row);
        }
        asc_sync_notify(PIPE_S, PIPE_MTE2, EVENT_ID1);
        asc_sync_wait(PIPE_S, PIPE_MTE2, EVENT_ID1);
    }
    if (paired < tiles) {
        int row[4];
        for (unsigned j = 0; j < 4; ++j) { row[j] = input[4ULL * paired + j]; }
        sum += insert_iterator_operator_assign_tile_simd_detail::tile_score(row);
    }
    output[0] = sum;
    asc_sync();
}
```

### SIMT 编程：收集有效分块

调用方 Packet 的 insert 是设备可调用成员。筛选值至少为 4 的分块，最多写四项，按结果位置加权求和。适配器保留筛选顺序。复制、转换或元素赋值通过本页的赋值运算完成。每个线程写出自己分块的结果。输入 [6,2,5,3,1,7,4,2] 输出 [16,15]。

网格覆盖 tiles 个分块，每个线程使用私有的四元素数组。 迭代器及其所引用的对象只在这次分块处理期间使用。

```cpp
#include <asc/std/iterator>
#include "simt_api/asc_simt.h"

namespace insert_iterator_operator_assign_tile_simt_detail {
struct Packet {
    using value_type = int;
    using iterator = int*;
    int values[4]{};
    int used = 0;
    CANN_ASC_STL_SIMT_API int* begin() { return values; }
    CANN_ASC_STL_SIMT_API int* end() { return values + used; }
    CANN_ASC_STL_SIMT_API iterator insert(iterator pos, int value)
    {
        const auto index = pos - values;
        for (int i = used; i > index; --i) { values[i] = values[i - 1]; }
        values[index] = value;
        ++used;
        return values + index;
    }
};

CANN_ASC_STL_SIMT_API int tile_score(int (&row)[4])
{
    using Writer = asc::std::insert_iterator<Packet>;
    Packet packet{};
    Writer out(packet, packet.begin());
    for (unsigned i = 0; i < 4; ++i) {
        if (row[i] >= 4) {
            if (i % 2 == 0) { out = static_cast<const int&>(row[i]); }
            else { out = int(row[i]); }
        }
    }
    int checksum = 0;
    for (int i = 0; i < packet.used; ++i) {
        checksum += (i + 1) * packet.values[i];
    }
    return checksum;
}
}

__global__ void insert_iterator_operator_assign_tile_simt(const int* input, int* output, unsigned tiles)
{
    const unsigned tile = blockIdx.x * blockDim.x + threadIdx.x;
    if (tile < tiles) {
        int row[4];
        for (unsigned j = 0; j < 4; ++j) { row[j] = input[4ULL * tile + j]; }
        output[tile] = insert_iterator_operator_assign_tile_simt_detail::tile_score(row);
    }
}
```

## 关联API

- [`asc::std::insert_iterator`](insert_iterator.md)
- [本头文件的接口列表](asc_std_iterator.md)
