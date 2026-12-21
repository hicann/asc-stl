# asc::std::wcscmp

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

头文件路径为：`<asc/std/cwchar>`。

`asc::std::wcscmp`按字符顺序比较两个宽字符串。

标准语义参考：[cppreference `cwchar`](https://en.cppreference.com/w/cpp/header/cwchar)。

## 函数原型

```cpp
namespace asc::std {
int wcscmp(const wchar_t* left, const wchar_t* right) noexcept;
} // namespace asc::std
```

## 参数说明

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `left` | 输入 | 参与比较的左侧宽字符串首地址，以空字符结尾。 |
| `right` | 输入 | 参与比较的右侧宽字符串首地址，以空字符结尾。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `int` | 返回小于零、等于零或大于零的比较结果，分别表示左侧序列小于、等于或大于右侧序列。 |

## 约束说明

- 开启断言时检查本次访问所需的指针。
- 18个标准函数名及23个可调用签名：wmemcpy/wmemmove/wmemchr/wmemcmp/wmemset、wcscpy/wcsncpy/wcscat/wcsncat、wcschr/wcsrchr、wcscmp/wcsncmp、wcsspn/wcscspn/wcspbrk/wcsstr/wcslen。
- 5个查找函数包含const与可变指针重载。
- Host委托系统，Device纯计算实现。
- Host、AI Core SIMD编程 和AI Core SIMT编程兼容plain-pointer域。

## 调用示例

### SIMT · 比较零结尾的轴标签

每行含两个长度为 3 的槽，均包含终止符。输出 -1、0 或 1 表示两个键的次序。 一维网格每线程处理一行。输入 `[65,66,0,65,67,0,90,0,0,65,0,0]` 得到 `[-1,1]`。

```cpp
#include <asc/std/cwchar>
#include <asc/std/cstddef>

__global__ void sort_axis_tags(const wchar_t* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const wchar_t* pair = input + 6 * i;
    const int order = asc::std::wcscmp(pair, pair + 3);
    output[i] = (order > 0) - (order < 0);
}
```

### SIMD · 按宽字符标签选择向量核搬运的通道

每条记录 16 个整数，首字为轴标签，位置 8 至 15 为载荷。在控制段将标签与 X 比较，仅搬运匹配的八个整数。输入和输出首地址按 32 字节对齐，每个向量核处理一行。

```cpp
#include <asc/std/cwchar>
#include <asc/std/cstddef>
#include "c_api/asc_simd.h"

__global__ __vector__ void copy_matching_axis(__gm__ int* records, __gm__ int* out, unsigned count)
{
    asc_init();
    const auto row = static_cast<asc::std::size_t>(block_idx);
    if (row >= count) {
        return;
    }
    const wchar_t tag[2] = {static_cast<wchar_t>(records[16 * row]), 0};
    const wchar_t x_axis[2] = {L'X', 0};
    if (asc::std::wcscmp(tag, x_axis) != 0) {
        return;
    }
    __ubuf__ int local[8];
    asc_copy_gm2ub(local, records + 16 * row + 8, sizeof(local));
    asc_sync_notify(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(out + 8 * row, local, sizeof(local));
    asc_sync();
}
```

## 关联API

- [本头文件的接口列表](asc_std_cwchar.md)
