# asc::std::format_string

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

`asc::std::format_string`标识在编译期校验格式语法的char格式串类型。

该接口自C++20+ 模式起提供。

标准语义参考：[cppreference `format`](https://en.cppreference.com/w/cpp/header/format)。

## 声明

```cpp
namespace asc::std {
template<class ...Args> using format_string = basic_format_string<char, type_identity_t<Args>...>;
} // namespace asc::std
```

## 约束说明

- basic_format_string<char,Args...>的编译期char数组构造与format_string别名。
- format_to_n_result<char*>及其out/size成员。
- 格式串内部仅接受已验证的{}、转义花括号和非bool/char标准整数d/x/X/o/b语法。
- Host、AI Core SIMD编程 和AI Core SIMT编程。

## 调用示例

### SIMT 编程 · 将通道掩码写成十六进制标签

每个线程将一个 8 位掩码写入独立的 8 字节槽，格式类型 `format_string<unsigned>` 与调用时的无符号实参一致。`{:X}` 使用大写十六进制。

```cpp
#include <asc/std/format>
#include <asc/std/cstddef>

__global__ void label_channel_masks(const unsigned char* input, char* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const asc::std::format_string<unsigned> pattern("M:{:X}");
    char* first = output + 8 * i;
    char* end = asc::std::format_to(first, pattern, static_cast<unsigned>(input[i]));
    *end = '\0';
}
```

一维网格覆盖 `count` 个掩码。输入 `[10, 240]` 时，输出槽依次保存 `M:A`、`M:F0` 和各自的结尾空字符。

## 关联API

- [本头文件的接口列表](asc_std_format.md)
