# asc::std::c32rtomb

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

包含公开头文件`<asc/std/cuchar>`，通过`asc::std::c32rtomb`将一个UTF编码单元转换为多字节输出。Host使用系统转换接口；Device只处理ASCII及空字符。

Host语义参考：[cppreference字符转换接口](https://en.cppreference.com/w/cpp/header/cuchar)。

## 函数原型

以下是设备侧声明。Host 端使用系统的 `std::c32rtomb`。

```cpp
namespace asc::std {
size_t c32rtomb(char* output, char32_t value, mbstate_t* state) noexcept;
}
```

## 参数说明

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `output` | 输出 | 可写目标缓冲区。Host需要容纳当前编码的最长序列；Device非空时至少容纳1字节。Device为空时不写入，但仍按value判断结果。 |
| `value` | 输入 | 待转换的char32_t编码单元。Device仅接受0至127；Host的代理项或多单元续接遵循系统接口。 |
| `state` | 输入/输出 | Host保留跨调用转换状态，空指针采用系统内部状态。Device不读写该参数。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `asc::std::size_t` | Host：成功返回写入字节数；编码错误返回`size_t(-1)`并设置错误状态。具体续接规则取决于本接口和系统区域设置。Device：value为0至127时返回1，否则返回`size_t(-1)`；不返回未完成状态。 |

## 约束说明

- Device不执行UTF多单元续接，不更新state。Host在连续转换中保持同一状态对象，转换不同序列时重新初始化状态。
- 设备端通过返回值报告编码错误，出错时不设置 `errno`。

## 调用示例

### SIMT · 导出码点并生成有效掩码

每个码点产生一个字节和一个标志。输入 `[0, 0x7f, 0x80]` 得到字节 `[0, 127, 63]` 和掩码 `[1, 1, 0]`。编码空字符也写入一个字节。使用一维网格覆盖 `count` 条记录，输入与各输出缓冲区独立。

```cpp
#include <asc/std/cuchar>
#include <asc/std/cstddef>

__global__ void export_label_bytes(const char32_t* units, char* labels, unsigned char* valid, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    char byte = '?';
    const auto length = asc::std::c32rtomb(&byte, units[i], nullptr);
    labels[i] = byte;
    valid[i] = length == 1;
}
```

### SIMD · 为分块描述符生成定长字符字段

每个向量核负责一行 8 个 32 位码点，在控制段逐个转为字节，用问号替代非 ASCII 值，再把 32 字节的标记字段从 UB 搬到 GM。输入按行连续，输出首地址按 32 字节对齐，容量为 `32 × count` 字节。启动 `count` 个向量核。首行码点 `[65, 66, 128, 67, 68, 69, 70, 71]` 生成 `AB?CDEFG`，其后 24 字节填零。

```cpp
#include <asc/std/cuchar>
#include "c_api/asc_simd.h"

__global__ __vector__ void pack_symbol_tile(__gm__ char32_t* codes, __gm__ unsigned char* fields, unsigned count)
{
    asc_init();
    const auto tile = static_cast<asc::std::size_t>(block_idx);
    if (tile >= count) {
        return;
    }
    __ubuf__ unsigned char field[32];
    for (unsigned j = 0; j < sizeof(field); ++j) {
        char byte = 0;
        if (j < 8) {
            byte = '?';
            asc::std::c32rtomb(&byte, codes[8 * tile + j], nullptr);
        }
        field[j] = static_cast<unsigned char>(byte);
    }
    asc_sync_notify(PIPE_S, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_S, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(fields + 32 * tile, field, sizeof(field));
    asc_sync();
}
```

## 关联API

- [本头文件的接口列表](asc_std_cuchar.md)
