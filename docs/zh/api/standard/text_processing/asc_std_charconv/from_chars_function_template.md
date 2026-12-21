# asc::std::from_chars（函数模板）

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

头文件路径为：`<asc/std/charconv>`。

`asc::std::from_chars`按指定进制解析字符范围中的整数。

标准语义参考：[cppreference `charconv`](https://en.cppreference.com/w/cpp/header/charconv)。

## 函数原型

各重载位于`asc::std`命名空间；整数模板的选择条件排除bool和字符编码类型。

```cpp
namespace asc::std {
template<class T, enable_if_t<__is_integer_v<T>, int> = 0>
constexpr from_chars_result from_chars(const char* first, const char* last, T& value, int base = 10) noexcept;
}
```

```cpp
namespace asc::std {
constexpr from_chars_result from_chars(const char* first, const char* last, signed char& value, int base = 10) noexcept;
}
```

```cpp
namespace asc::std {
constexpr from_chars_result from_chars(const char* first, const char* last, unsigned char& value, int base = 10) noexcept;
}
```

## 参数说明

**模板参数（仅整数模板）**

| 参数名 | 描述 |
| --- | --- |
| `T` | 标准有符号或无符号整数类型；不含bool、char、wchar_t、char8_t、char16_t和char32_t。char及signed/unsigned char另有固定重载。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `first` | 输入 | 有效字符范围的起点，须与last属于同一缓冲区。 |
| `last` | 输入 | 字符范围的末尾后一位置。 |
| `value` | 输入/输出 | 接收解析值；失败时保持原值。 |
| `base` | 输入 | 进制，2至36；省略时为10。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `from_chars_result` | ptr指向解析停止位置，ec为空错误码时成功并写入value；无匹配字符或超出可表示范围时报告对应错误，value保持原值。 |

## 约束说明

- 整数转换要求区间 `[first, last)` 有效。开启断言时检查区间顺序，空区间仍通过返回值报告转换结果。
- 支持所有标准有符号/无符号整数类型以及2至36进制。
- 不跳过前导空白，不接受前导`+`；仅有符号目标接受`-`。即使`base`为16，也不会自动跳过`0x`前缀。
- 字符串张量转整数时，`ec == errc{}`只表示成功解析了数值前缀。若业务要求整个字段都是整数，还须检查`ptr == last`；例如`"42x"`会成功解析42，但停止于`x`。空白裁剪应由调用方明确完成，失败时不可使用旧的`value`作为本行输出。
- AI Core SIMD编程 缓冲区必须是local或generic地址空间的普通char指针。

## 调用示例

### SIMT 编程：读取一行量化参数

每行是连续 7 个 ASCII 字符，依次为 3 位十进制通道号、2 字符有符号偏移和 2 位十六进制标志。分别解析到 `unsigned`、`signed char` 和 `unsigned char`。三个字段全部消耗完才写入输出的三个 `int`，任一字段无效写 `[-1, 0, 0]`。两行 `"007-180"` 和 `"128+27f"` 产生 `[7, -1, 128]` 和 `[-1, 0, 0]`，后者的前导加号不符合整数解析规则。

按一维网格启动至少 `count` 个线程。输入、输出使用独立缓冲区，超出任务数的线程直接返回。

```cpp
#include <asc/std/charconv>
#include <asc/std/cstddef>

__global__ void parse_quantization_records(const char* records, int* values, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const char* row = records + 7 * i;
    unsigned channel = 0;
    signed char offset = 0;
    unsigned char flags = 0;
    const auto a = asc::std::from_chars(row, row + 3, channel);
    const auto b = asc::std::from_chars(row + 3, row + 5, offset);
    const auto c = asc::std::from_chars(row + 5, row + 7, flags, 16);
    const bool valid = a && b && c && a.ptr == row + 3 && b.ptr == row + 5 && c.ptr == row + 7;
    values[3 * i] = valid ? static_cast<int>(channel) : -1;
    values[3 * i + 1] = valid ? offset : 0;
    values[3 * i + 2] = valid ? flags : 0;
}
```

### SIMD 编程：按两字符编号搬运特征块

每个向量核负责一块输出。从 `order` 读取两个十进制 ASCII 字符到普通局部数组，通过 `from_chars` 得到输入块编号，校验编号后再搬运 8 个 `unsigned`。输入与输出互不重叠且按 32 字节对齐。启动 3 核，输入含 3 块、顺序字段为 `["02", "00", "99"]` 时，输出前两块分别复制输入第 2、0 块，非法的第 3 个字段保留该输出块的初值。

```cpp
#include <asc/std/charconv>
#include <asc/std/cstddef>
#include "c_api/asc_simd.h"

__global__ __vector__ void gather_named_tiles(__gm__ const char* order, __gm__ unsigned* input,
                                              __gm__ unsigned* output, unsigned input_tiles)
{
    asc_init();
    const asc::std::size_t row = block_idx;
    const char digits[2] = {order[2 * row], order[2 * row + 1]};
    unsigned id = 0;
    const auto parsed = asc::std::from_chars(digits, digits + 2, id);
    if (!parsed || parsed.ptr != digits + 2 || id >= input_tiles) {
        return;
    }
    __ubuf__ unsigned tile[8];
    asc_copy_gm2ub(tile, input + static_cast<asc::std::size_t>(id) * 8, sizeof(tile));
    asc_sync_notify(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + row * 8, tile, sizeof(tile));
    asc_sync();
}
```

## 关联API

- [本头文件的接口列表](asc_std_charconv.md)
