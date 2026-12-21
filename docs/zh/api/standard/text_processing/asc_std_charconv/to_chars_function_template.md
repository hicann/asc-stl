# asc::std::to_chars（函数模板）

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

`asc::std::to_chars`按指定进制把整数写入调用方提供的字符缓冲区。

标准语义参考：[cppreference `charconv`](https://en.cppreference.com/w/cpp/header/charconv)。

## 函数原型

各重载位于`asc::std`命名空间；整数模板的选择条件排除bool和字符编码类型。

```cpp
namespace asc::std {
template<class T, enable_if_t<__is_integer_v<T>, int> = 0>
constexpr to_chars_result to_chars(char* first, char* last, T value, int base = 10) noexcept;
}
```

```cpp
namespace asc::std {
constexpr to_chars_result to_chars(char* first, char* last, signed char value, int base = 10) noexcept;
}
```

```cpp
namespace asc::std {
constexpr to_chars_result to_chars(char* first, char* last, unsigned char value, int base = 10) noexcept;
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
| `first` | 输出 | 有效字符范围的起点，须与last属于同一缓冲区。 |
| `last` | 输入 | 字符范围的末尾后一位置。 |
| `value` | 输入 | 待写出的整数值。 |
| `base` | 输入 | 进制，2至36；省略时为10。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `to_chars_result` | ptr指向输出末尾，ec为空错误码时成功；容量不足时报告value_too_large，base非法时报告invalid_argument；不会自动写入终止空字符。 |

## 约束说明

- 整数转换要求区间 `[first, last)` 有效。开启断言时检查区间顺序，空区间仍通过返回值报告转换结果。
- 支持所有标准有符号/无符号整数类型以及2至36进制。
- 在整数张量规范化为十进制字符串的场景中，成功输出范围为`[first, result.ptr)`，其长度不含终止空字符。负数还需要为符号预留一个字符；若后续接口要求C字符串，须另外预留并写入`'\0'`。
- 容量不足时`ec`为`value_too_large`、`ptr`为`last`，范围内的字符内容未指定，不能把部分写出的字符作为有效结果；有效缓冲区之外不得写入。调用方应先检查错误码，再发布输出长度及内容。
- AI Core SIMD编程 缓冲区必须是local或generic地址空间的普通char指针。

## 调用示例

### SIMT 编程：将三个量化参数输出到定宽字段

输入每行有三个整数，依次为通道号 (0～999)、有符号偏移 (−128～127)、标志字节 (0～255)。每线程分别调用无符号整数模板、有符号字符和无符号字符重载。字段分别保留 3、4、2 个字符，前两个用十进制，最后一个用十六进制。空余位置补空格。输入 `[7, -1, 128]`，输出三个相邻字段 `"7  "`、`"-1  "`、`"80"`。

按一维网格启动至少 `count` 个线程。输入、输出使用独立缓冲区，超出任务数的线程直接返回。

```cpp
#include <asc/std/charconv>
#include <asc/std/cstddef>

__global__ void format_quantization_records(const int* values, char* records, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int* row = values + 3 * i;
    char* out = records + 9 * i;
    for (unsigned col = 0; col < 9; ++col) {
        out[col] = ' ';
    }
    const auto a = asc::std::to_chars(out, out + 3, static_cast<unsigned>(row[0]));
    const auto b = asc::std::to_chars(out + 3, out + 7, static_cast<signed char>(row[1]));
    const auto c = asc::std::to_chars(out + 7, out + 9, static_cast<unsigned char>(row[2]), 16);
    if (!a || !b || !c) {
        for (unsigned col = 0; col < 9; ++col) {
            out[col] = '*';
        }
    }
}
```

## 关联API

- [本头文件的接口列表](asc_std_charconv.md)
