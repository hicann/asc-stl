# asc::std::format_to_n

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

`asc::std::format_to_n`校验格式串并在调用方容量或结果大小约束内完成定长格式化。

该接口自C++20+ 模式起提供。

标准语义参考：[cppreference `format`](https://en.cppreference.com/w/cpp/header/format)。

## 函数原型

```cpp
namespace asc::std {
template<class... Args> constexpr format_to_n_result<char*> format_to_n(char* output, ptrdiff_t count, format_string<Args...> format, Args&&... args) noexcept;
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
| `output` | 输出 | 接收格式化字符的输出迭代器；原始指针须指向足够的可写存储。最多写入指定的n个字符；返回信息区分实际写入位置与完整结果长度。 |
| `count` | 输入 | 最多写入的字符数；count <= 0时不写入，仍计算完整结果长度。 |
| `format` | 输入 | 编译期校验的格式串；替换字段、格式说明与args中的对应实参匹配。 |
| `args` | 输入 | 与格式串替换字段对应的值；按其实际类型格式化。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `format_to_n_result<char *>` | out为实际写入末尾；size为完整格式化结果长度，可能大于count；不自动追加空字符。 |

## 约束说明

- 开启断言时，在实际写入字符前检查输出指针。
- 自C++20起提供。支持bool、char、C字符串的默认格式，以及非bool/char标准整数的默认格式和d/x/X/o/b进制格式。
- 支持转义花括号，不进行动态分配；格式串与实参须满足类型及字段要求。
- 调用方负责可写缓冲区容量及其生命周期；format_to需要完整容量，format_to_n最多写入max(count, 0)个字符。
- 可在Host、AI Core SIMD编程和AI Core SIMT编程使用。

## 调用示例

### SIMT 编程 · 限制错误标签的写入长度

为每条诊断记录预留 5 个字节。一个线程最多写入 4 个正文字符，最后一个可用字节留给结尾空字符。`result.out` 是实际写入结束的位置，即使截断也可在这里补零。

```cpp
#include <asc/std/format>
#include <asc/std/cstddef>

__global__ void bounded_labels(const unsigned char* input, char* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    char* slot = output + 5 * i;
    auto result = asc::std::format_to_n(slot, 4, "E={}", static_cast<unsigned>(input[i]));
    *result.out = '\0';
}
```

一维网格覆盖 `count` 项。输入 `[5, 42, 255]` 对应 `E=5`、`E=42`、`E=25`；最后一项的完整长度为 5 个字符，实际写入 4 个。

## 关联API

- [本头文件的接口列表](asc_std_format.md)
