# asc::std::toupper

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

头文件路径为：`<asc/std/cctype>`。

`asc::std::toupper`将小写字母转换为对应大写字母；无对应转换时返回原值。

标准语义参考：[cppreference `cctype`](https://en.cppreference.com/w/cpp/header/cctype)。

## 函数原型

```cpp
namespace asc::std {
int toupper(int value) noexcept;
} // namespace asc::std
```

## 参数说明

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入 | 传入一个 `int`，其值为字节的无符号编码或输入结束标记 `EOF`。 |

## 返回值说明

| 返回类型 | 含义 |
| --- | --- |
| `int` | 将 a–z 映射到 A–Z；设备对其他输入保留原值，包括 EOF。 |

## 约束说明

传入 int 值。跨环境可用的输入是 EOF 或可用 unsigned char 表示的值。若输入来自可能带符号的 char，先转成 unsigned char，再提升为 int；由读入函数返回的 EOF 应原样传递。设备使用固定 C 规则；Host 委托给标准库并遵循它的字符分类规则。

## 调用示例

### SIMT 编程 · 规范化轴标签

张量描述符用大写字节存储轴标签。对输入标记逐字节转大写，分隔符原样写出。使用一维网格覆盖 `count` 项。输入有 `count` 个字节，独立的输出缓冲区有 `count` 个字节。

```cpp
#include <asc/std/cctype>
#include <asc/std/cstddef>

__global__ void canonicalize_axis_names(const unsigned char* input, unsigned char* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    output[i] = static_cast<unsigned char>(asc::std::toupper(input[i]));
}
```

`"nCh,w"` → `"NCH,W"`。

### SIMD 编程 · 按通道标签提取平面

一行图像按 R、G、B 三个平面存储，各有 8 个 float。启动一个向量核，在控制段将请求的 ASCII 标签转为大写并选中平面，再搬运该平面的 32 字节。输入、输出分别为 32 字节对齐的 24 个和 8 个 float，使用独立缓冲区。

```cpp
#include <asc/std/cctype>
#include "c_api/asc_simd.h"

__global__ __vector__ void select_color_plane(__gm__ float* rgb, __gm__ float* out, unsigned char label)
{
    const int channel = asc::std::toupper(label);
    if (channel != 'R' && channel != 'G' && channel != 'B') {
        return;
    }
    asc_init();
    const unsigned plane = channel == 'R' ? 0 : (channel == 'G' ? 1 : 2);
    __ubuf__ float local[8];
    asc_copy_gm2ub(local, rgb + 8 * plane, sizeof(local));
    asc_sync_notify(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(out, local, sizeof(local));
    asc_sync();
}
```

标签 `'g'` 选中 G 平面。若输入依次为 `0…23`，输出为 `[8, 9, 10, 11, 12, 13, 14, 15]`。其他非 RGB 标签直接返回。

## 关联API

- [本头文件的接口列表](asc_std_cctype.md)
