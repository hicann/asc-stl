# asc::std::strncmp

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

头文件路径为：`<asc/std/cstring>`。

`asc::std::strncmp`最多比较指定数量的窄字符。

标准语义参考：[cppreference `cstring`](https://en.cppreference.com/w/cpp/header/cstring)。

## 函数原型

```cpp
namespace asc::std {
[[nodiscard]] constexpr int strncmp(const char* left, const char* right, size_t count);
}
```

## 参数说明

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `left` | 输入 | 参与比较的左侧窄字符串首地址，以空字符结尾；最多比较前count个字符。 |
| `right` | 输入 | 参与比较的右侧窄字符串首地址，以空字符结尾；最多比较前count个字符。 |
| `count` | 输入 | 参与比较的最大字符数。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `int` | 返回小于零、等于零或大于零的比较结果，分别表示左侧序列小于、等于或大于右侧序列。 |

## 约束说明

- 计数非零时，开启库断言会检查指针非空。计数为零时不访问元素。调用方须保证实际访问范围有效。
- 在Host侧和AI Core SIMT编程中使用普通指针。
- AI Core SIMD编程中使用local或generic地址空间的普通指针。
- 只比较前 count 个字符，遇到空字符便提前停止。没有空字符的输入至少须有 count 个可读字符。count 为零时返回 0。

## 调用示例

### SIMT 编程：按协议前缀分派记录

使用一维网格覆盖 `count` 条记录，每个有效线程处理一条。每条二进制记录的头部恰有 6 个可读字节，无需带字符串终止符。只比较前 3 个字节与 `"V2:"`、`"V1:"`，避免扫描记录之外的数据。头部 `"V2:abc"`、`"V2x123"`、`"V1:abc"` 得到 `[2,0,1]`。

```cpp
#include <asc/std/cstring>

__global__ void select_packet_version(const char* headers, unsigned* version, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const auto header = headers + 6 * i;
    version[i] = asc::std::strncmp(header, "V2:", 3) == 0 ? 2u
               : asc::std::strncmp(header, "V1:", 3) == 0 ? 1u : 0u;
}
```

## 关联API

- [本头文件的接口列表](asc_std_cstring.md)
