# ::operator new[]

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

头文件路径为：`<asc/std/new>`。

全局数组placement `operator new[]`使用调用方提供的存储地址，接口不分配内存。

标准语义参考：[cppreference `new`](https://en.cppreference.com/w/cpp/header/new)。

## 函数原型

```cpp
void* operator new[](__SIZE_TYPE__, void* ptr) noexcept;
```

## 参数说明

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| 未命名的 `size_t` | 输入 | 请求构造的数组占用的字节数。函数直接返回第二个参数，无需按此大小申请空间。 |
| `ptr` | 输入 | 类型为 `void*`，指向调用方准备的存储。该区域须容纳整个数组，并满足元素类型的对齐要求。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `void*` | 返回调用方提供的定位存储地址。 |

## 约束说明

- 该重载支持 Host、AI Core SIMD 和 AI Core SIMT。`ptr` 须指向具有足够大小和对齐的存储。

字节数应覆盖全部元素。定位 new[] 表达式负责逐个构造；管理非平凡析构类型时，应按构造的逆序析构各元素，再释放底层存储。长度为零时仍须提供有效的存储地址，不能访问其元素。

## 调用示例

### SIMD 编程：在给定存储中展开分块元素

在调用方提供的空间构造两个元素并求和。有效数量为零时用零长度 placement new[]，直接返回零。数量范围为 0 到 2。输入 [3,2,9,0] 输出 [7,0]。

输入将各分块的两个 int 连续存放，输出每块一个结果；两者独立且首地址按 32 字节对齐。每个矢量核把最多 8 对输入一次搬入 UB，在本核处理记录后批量写回。11 个分块启动 2 个核，分别处理 8 对和 3 对，尾核只写 3 个结果。

```cpp
#include <asc/std/new>
#include "c_api/asc_simd.h"

namespace operator_new_array_tiles_simd_detail {
__aicore__ int process(int a, int b)
{
    alignas(int) unsigned char bytes[2 * sizeof(int)];
    void* address = ::operator new[](sizeof(bytes), static_cast<void*>(bytes));
    if (b == 0) {
        int* empty = ::new (address) int[0];
        return empty == address ? 0 : -1;
    }
    int* expanded = ::new (address) int[2]{a, a + 1};
    return b == 1 ? expanded[0] : expanded[0] + expanded[1];
}
}

__global__ __vector__ void operator_new_array_tiles_simd(__gm__ int* input, __gm__ int* output, unsigned tiles)
{
    asc_init();
    const unsigned first = 8 * block_idx;
    if (first >= tiles) { return; }
    const unsigned count = tiles - first < 8 ? tiles - first : 8;
    __ubuf__ int pairs[16];
    __ubuf__ int results[8];
    asc_copy_gm2ub_align(pairs, input + 2 * first, 2 * count * sizeof(int));
    asc_sync_notify(PIPE_MTE2, PIPE_S, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_S, EVENT_ID0);

    for (unsigned i = 0; i < count; ++i) {
        results[i] = operator_new_array_tiles_simd_detail::process(pairs[2 * i], pairs[2 * i + 1]);
    }
    asc_sync_notify(PIPE_S, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_S, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm_align(output + first, results, count * sizeof(int));
    asc_sync();
}
```

### SIMT 编程：在给定存储中展开分块元素

在调用方提供的空间构造两个元素并求和。有效数量为零时用零长度 placement new[]，直接返回零。数量范围为 0 到 2。输入 [3,2,9,0] 输出 [7,0]。

每个 SIMT 线程处理一个分块，网格覆盖 tiles 个分块。 每个分块读取连续两个 int，所有局部记录均归该次调用所有。空输入只需传入 tiles = 0。

```cpp
#include <asc/std/new>
#include "simt_api/asc_simt.h"

namespace operator_new_array_tiles_simt_detail {
CANN_ASC_STL_SIMT_API int process(int a, int b)
{
    alignas(int) unsigned char bytes[2 * sizeof(int)];
    void* address = ::operator new[](sizeof(bytes), static_cast<void*>(bytes));
    if (b == 0) {
        int* empty = ::new (address) int[0];
        return empty == address ? 0 : -1;
    }
    int* expanded = ::new (address) int[2]{a, a + 1};
    return b == 1 ? expanded[0] : expanded[0] + expanded[1];
}
}

__global__ void operator_new_array_tiles_simt(const int* input, int* output, unsigned tiles)
{
    const unsigned tile = blockIdx.x * blockDim.x + threadIdx.x;
    if (tile < tiles) {
        output[tile] = operator_new_array_tiles_simt_detail::process(input[2 * tile], input[2 * tile + 1]);
    }
}
```

## 关联API

- [本头文件的接口列表](asc_std_new.md)
