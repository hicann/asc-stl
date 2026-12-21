# asc::std::strcpy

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

`asc::std::strcpy`复制以零字符结尾的窄字符串。

标准语义参考：[cppreference `cstring`](https://en.cppreference.com/w/cpp/header/cstring)。

## 函数原型

```cpp
namespace asc::std {
constexpr char* strcpy(char* destination, const char* source);
}
```

## 参数说明

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `destination` | 输出 | destination须可写且至少容纳strlen(source)+1字节，包括终止空字符。 |
| `source` | 输入 | 指向可读的零终止源字符串的 const char*。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `char *` | 返回目标缓冲区的起始指针。 |

## 约束说明

- 字符串输入须为有效的非空指针，允许指向空字符串。开启库断言时检查空指针。调用方仍须保证终止字符和存储范围有效。
- 在Host侧和AI Core SIMT编程中使用普通指针。
- AI Core SIMD编程中使用local或generic地址空间的普通指针。
- 两个范围不得重叠。目标容量至少为 `strlen(source) + 1` 个字符，其中一个位置用于终止空字符。

## 调用示例

### SIMT 编程：复制零终止特征名

使用一维网格覆盖 `count` 条记录，每个有效线程处理一条。特征名在独立的 8 字节槽中保存。约定输入每槽在前 8 字节内含终止符，因此同样大小的输出可完整容纳名称及其结尾。`["edge","x",""]` 得到相同的三个字符串。终止符后的字节不属于名称。

```cpp
#include <asc/std/cstring>

__global__ void copy_feature_names(const char* source, char* names, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const auto name = source + 8 * i;
    auto destination = names + 8 * i;
    asc::std::strcpy(destination, name);
}
```

## 关联API

- [本头文件的接口列表](asc_std_cstring.md)
