# asc::std::towupper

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

头文件路径为：`<asc/std/cwctype>`。

`asc::std::towupper`将小写字母转换为对应大写字母；无对应转换时返回原值。

标准语义参考：[cppreference `cwctype`](https://en.cppreference.com/w/cpp/header/cwctype)。

## 函数原型

```cpp
namespace asc::std {
wint_t towupper(wint_t value) noexcept;
} // namespace asc::std
```

## 参数说明

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入 | 宽字符的 `wint_t` 编码，也可以传入结束标记 `WEOF`。 |

## 返回值说明

| 返回类型 | 含义 |
| --- | --- |
| `wint_t` | 将 a–z 映射到 A–Z；设备对其他输入保留原值，包括 WEOF。 |

## 约束说明

传入 wint_t 类型的宽字符值，或结束标记 WEOF。Host 要求普通输入可以用 wchar_t 表示。设备使用固定 C 规则；Host 委托给标准库并遵循它的字符分类规则。

## 调用示例

### SIMT · 统一宽字符轴名的大写形式

ASCII 小写字母转大写，其余码元原值保留。输入是每项 1 个 `wint_t` 的定宽字段，按设备固定 C 区域设置处理。每线程写一项结果。码元数值 `[110, 67, 104, 946]` 对应输出 `[78, 67, 72, 946]`。

```cpp
#include <asc/std/cwctype>
#include <asc/std/cstddef>

__global__ void wide_canonicalize_axis_names(const asc::std::wint_t* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    output[i] = static_cast<int>(asc::std::towupper(input[i]));
}
```

### SIMD · 按宽字符轴标签选择要写出的分块

每核处理一行 16 个整数，首字为宽字符标签，位置 8 至 15 为数据。将标签转为大写，仅把 X 轴的数据搬到对应的 8 字输出槽。其他槽保留原值。输入、输出均按 32 字节对齐。启动 `count` 个向量核。

```cpp
#include <asc/std/cwctype>
#include <asc/std/cstddef>
#include "c_api/asc_simd.h"

__global__ __vector__ void copy_wide_axis_rows(__gm__ int* records, __gm__ int* out, unsigned count)
{
    asc_init();
    const auto row = static_cast<asc::std::size_t>(block_idx);
    if (row >= count || asc::std::towupper(records[16 * row]) != L'X') {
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

- [本头文件的接口列表](asc_std_cwctype.md)
