# asc::std::strncpy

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

`asc::std::strncpy`按指定宽度复制窄字符串并依标准规则填充。

标准语义参考：[cppreference `cstring`](https://en.cppreference.com/w/cpp/header/cstring)。

## 函数原型

```cpp
namespace asc::std {
constexpr char* strncpy(char* destination, const char* source, size_t count);
}
```

## 参数说明

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `destination` | 输出 | destination须可写且至少容纳count个字符。源较短时补零，源长度达到count时不会追加终止空字符。 |
| `source` | 输入 | 指向可读源字符的 const char*。传入的范围须含终止空字符，或至少有 count 个可读字符。 |
| `count` | 输入 | size_t 类型的字符数量上限。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `char *` | 返回目标缓冲区的起始指针。 |

## 约束说明

- 计数非零时，开启库断言会检查指针非空。计数为零时不访问元素。调用方须保证实际访问范围有效。
- 在Host侧和AI Core SIMT编程中使用普通指针。
- AI Core SIMD编程中使用local或generic地址空间的普通指针。
- 两个范围不得重叠。恰好写入 `count` 个字符；若前 `count` 个源字符均非零，目标中不会自动添加终止符。

## 调用示例

### SIMT 编程：编码四字节定宽标签

使用一维网格覆盖 `count` 条记录，每个有效线程处理一条。输入每槽 8 字节并含终止符，输出是独立的 4 字节定宽字段。短名字自动补零，至少四个字符的名字只保留前四字节，结果可无终止符。输入 `"AB"`、`"depth"`、`""` 分别得到 `[{A,B,0,0},{d,e,p,t},{0,0,0,0}]`。下游按四字节读取。

```cpp
#include <asc/std/cstring>

__global__ void pack_fixed_labels(const char* names, char* fields, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const auto name = names + 8 * i;
    asc::std::strncpy(fields + 4 * i, name, 4);
}
```

## 关联API

- [本头文件的接口列表](asc_std_cstring.md)
