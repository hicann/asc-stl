# asc::std::format_to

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

头文件路径为：`<asc/std/format>`。

`asc::std::format_to`校验格式串并在调用方容量或结果大小约束内完成定长格式化。

该接口自C++20+ 模式起提供。

标准语义参考：[cppreference `format`](https://en.cppreference.com/w/cpp/header/format)。

## 函数原型

```cpp
namespace asc::std {
template<class... Args> constexpr char* format_to(char* output, format_string<Args...> format, Args&&... args) noexcept;
} // namespace asc::std
```

## 参数说明

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `Args` | 格式化实参的类型列表，由args推导。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `output` | 输出 | 接收格式化字符的输出迭代器；原始指针须指向足够的可写存储。 |
| `format` | 输入 | 编译期校验的格式串；替换字段、格式说明与args中的对应实参匹配。 |
| `args` | 输入 | 与格式串替换字段对应的值；按其实际类型格式化。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `char *` | 返回最后写入字符的后一位置；它仍指向output提供的存储。不会自动追加空字符。 |

## 约束说明

- 开启断言时，在实际写入字符前检查输出指针。
- 自C++20起提供。支持bool、char、C字符串的默认格式，以及非bool/char标准整数的默认格式和d/x/X/o/b进制格式。
- 支持转义花括号，不进行动态分配；格式串与实参须满足类型及字段要求。
- 调用方负责可写缓冲区容量及其生命周期；format_to需要完整容量，format_to_n最多写入max(count, 0)个字符。
- 可在Host、AI Core SIMD编程和AI Core SIMT编程使用。

## 调用示例

### SIMT 编程 · 拼接定界的设备诊断行

每线程输出一条 ASCII 记录：先将无符号字节编号转为十进制，随后用 `format_to` 返回的结束指针补写换行。每条记录占独立的 8 字节槽，最长为 `id=255` 加换行和结尾空字符，正好 8 字节。

```cpp
#include <asc/std/format>
#include <asc/std/cstddef>

__global__ void write_trace_rows(const unsigned char* input, char* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    char* first = output + 8 * i;
    char* end = asc::std::format_to(first, "id={}", static_cast<unsigned>(input[i]));
    *end++ = '\n';
    *end = '\0';
}
```

按一维网格覆盖 `count` 项。输入 `[0, 255]` 时，记录为 `"id=0\n"` 和 `"id=255\n"`。

### SIMD 编程 · 写出每个分块的诊断标签

每个向量核在控制段把自己的分块编号写成 ASCII 文本，再通过 UB 将 32 字节的定长记录搬到 GM。输出首地址按 32 字节对齐，分配 `32 × count` 字节。启动 `count` 个向量核，编号为 0、1 的分块分别写入 `tile=0`、`tile=1`，每条记录的剩余字节为零。

```cpp
#include <asc/std/format>
#include <asc/std/cstddef>
#include "c_api/asc_simd.h"

__global__ __vector__ void write_tile_header(__gm__ unsigned char* headers, unsigned count)
{
    asc_init();
    const unsigned tile = static_cast<unsigned>(block_idx);
    if (tile >= count) {
        return;
    }
    char label[32] = {};
    asc::std::format_to(label, "tile={}", tile);
    __ubuf__ unsigned char row[32];
    for (unsigned j = 0; j < sizeof(row); ++j) {
        row[j] = static_cast<unsigned char>(label[j]);
    }
    asc_sync_notify(PIPE_S, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_S, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(headers + static_cast<asc::std::size_t>(tile) * sizeof(row), row, sizeof(row));
    asc_sync();
}
```

## 关联API

- [本头文件的接口列表](asc_std_format.md)
