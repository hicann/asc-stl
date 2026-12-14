# asc::std::chars_format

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

`asc::std::chars_format`由`<asc/std/charconv>`提供，[charconv.syn] 格式词表位掩码枚举，枚举值独立于宿主标准库，hosted与设备编译共享同一表示

标准语义参考：[cppreference `charconv`](https://en.cppreference.com/w/cpp/header/charconv)。

## 声明

```cpp
enum class chars_format { scientific = 0x1, fixed = 0x2, hex = 0x4, general = fixed | scientific };
```

## 约束说明

- [charconv.syn] 格式词表位掩码枚举，枚举值独立于宿主标准库，hosted与设备编译共享同一表示。

## 调用示例

### SIMT 编程：筛选十进制字段的格式标签

每行的 32 位整数是字段声明的格式标签。导出十进制特征时，允许 `fixed`、`scientific` 及二者的组合 `general`。每线程保留非空且仅含允许位的标签，写 1 表示接受。输入 `[1, 2, 3, 4, 5, 0]`，输出 `[1, 1, 1, 0, 0, 0]`。此处使用的是格式枚举的位运算。当前公开头仅提供整数文本转换。

按一维网格启动至少 `count` 个线程。输入、输出使用独立缓冲区，超出任务数的线程直接返回。

```cpp
#include <asc/std/charconv>
#include <asc/std/cstddef>

__global__ void accept_decimal_formats(const unsigned* tags, unsigned char* accepted, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const auto format = static_cast<asc::std::chars_format>(tags[i]);
    constexpr auto allowed = asc::std::chars_format::fixed | asc::std::chars_format::scientific;
    const auto empty = asc::std::chars_format{};
    accepted[i] = format != empty && (format & ~allowed) == empty;
}
```

## 关联API

- [本头文件的接口列表](asc_std_charconv.md)
