# asc::std::strlen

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

`asc::std::strlen`计算窄字符串终止零字符之前的长度。

标准语义参考：[cppreference `cstring`](https://en.cppreference.com/w/cpp/header/cstring)。

## 函数原型

```cpp
namespace asc::std {
[[nodiscard]] constexpr size_t strlen(const char* value);
}
```

## 参数说明

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入 | 被测量的窄字符串首地址，以空字符结尾。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `size_t` | 返回终止零字符之前的字符数量，不包含终止字符。 |

## 约束说明

- 字符串输入须为有效的非空指针，允许指向空字符串。开启库断言时检查空指针。调用方仍须保证终止字符和存储范围有效。
- 在Host侧和AI Core SIMT编程中使用普通指针。
- AI Core SIMD编程中使用local或generic地址空间的普通指针。
- value 指向可读的零终止字符序列。扫描在第一个空字符处停止，返回的 size_t 长度不含该空字符。

## 调用示例

### SIMT 编程：计算标签的有效字节数

使用一维网格覆盖 `count` 条记录，每个有效线程处理一条。为后续紧凑存储计算每个标签的长度。每个输入槽有 8 字节，并保证其中出现终止符。长度不计该终止符，也不计槽尾填充。输入 `["rgb","","mask"]` 得到 `[3,0,4]`。

```cpp
#include <asc/std/cstring>

__global__ void measure_tensor_labels(const char* labels, asc::std::size_t* lengths, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const auto label = labels + 8 * i;
    lengths[i] = asc::std::strlen(label);
}
```

## 关联API

- [本头文件的接口列表](asc_std_cstring.md)
