# asc::std::strcat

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

`asc::std::strcat`把窄字符串追加到目标字符串末尾。

标准语义参考：[cppreference `cstring`](https://en.cppreference.com/w/cpp/header/cstring)。

## 函数原型

```cpp
namespace asc::std {
constexpr char* strcat(char* destination, const char* source) noexcept;
}
```

## 参数说明

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `destination` | 输入/输出 | destination进入调用时须已包含终止空字符；容量至少为原目标长度+strlen(source)+1。 |
| `source` | 输入 | 指向可读的零终止源字符串的 const char*。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `char *` | 返回目标缓冲区的起始指针。 |

## 约束说明

- 字符串输入须为有效的非空指针，允许指向空字符串。开启库断言时检查空指针。调用方仍须保证终止字符和存储范围有效。
- 在Host侧和AI Core SIMT编程中使用普通指针。
- AI Core SIMD编程中使用local或generic地址空间的普通指针。
- 两个字符串不得重叠。`destination` 至少能容纳两个原字符串的字符数之和再加一个终止空字符。

## 调用示例

### SIMT 编程：构造带数据类型的通道标签

使用一维网格覆盖 `count` 条记录，每个有效线程处理一条。输入每槽 6 字节，内有以零终止的通道名，最多 5 个字符。输出每槽 10 字节，足以容纳原名、三个后缀字符和新的终止符。先复制得到已终止的目标字符串，再追加 `:U8`。输入 `["Y","RGB",""]` 得到 `["Y:U8","RGB:U8",":U8"]`。源和目标互不重叠。

```cpp
#include <asc/std/cstring>

__global__ void add_layout_suffix(const char* names, char* tagged, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const auto name = names + 6 * i;
    auto label = tagged + 10 * i;
    asc::std::strcpy(label, name);
    asc::std::strcat(label, ":U8");
}
```

## 关联API

- [本头文件的接口列表](asc_std_cstring.md)
