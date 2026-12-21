# asc::std::strstr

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

`asc::std::strstr`查找子字符串首次出现的位置。

标准语义参考：[cppreference `cstring`](https://en.cppreference.com/w/cpp/header/cstring)。

## 函数原型

```cpp
namespace asc::std {
[[nodiscard]] constexpr const char* strstr(const char* value, const char* needle) noexcept;
}
```

```cpp
namespace asc::std {
[[nodiscard]] constexpr char* strstr(char* value, const char* needle) noexcept;
}
```

## 参数说明

### 原型1的参数

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入 | `const char*`。以空字符结尾的字符串首地址。 |
| `needle` | 输入 | 待查找的子串，以空字符结尾的窄字符串；为空串时直接返回value。 |

### 原型2的参数

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入 | `char*`。以空字符结尾的字符串首地址。 |
| `needle` | 输入 | 待查找的子串，以空字符结尾的窄字符串；为空串时直接返回value。 |

## 返回值说明

| 适用原型 | 返回值类型 | 含义 |
| --- | --- | --- |
| 原型1 | `const char *` | 返回匹配位置的指针；没有匹配项时返回空指针。 |
| 原型2 | `char *` | 返回匹配位置的指针；没有匹配项时返回空指针。 |

## 约束说明

- 字符串输入须为有效的非空指针，允许指向空字符串。开启库断言时检查空指针。调用方仍须保证终止字符和存储范围有效。
- 在Host侧和AI Core SIMT编程中使用普通指针。
- AI Core SIMD编程中使用local或generic地址空间的普通指针。
- 查找不会改写原字符串。匹配时返回的指针指向原字符串，须在该字符串仍有效时使用。

## 调用示例

### SIMT 编程：统一过滤器标签

使用一维网格覆盖 `count` 条记录，每个有效线程处理一条。输入和输出使用独立的 12 字节槽，每个输入槽含完整的终止符。只读重载找到 `"op:"` 后取其后缀；可写重载定位第一个 `"old"`，将三个字符原位改成等长的 `"new"`。输入 `["op:old","op:new","raw"]` 得到 `["new","new","raw"]`。

```cpp
#include <asc/std/cstring>

__global__ void normalize_filter_labels(const char* specs, char* filters, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const auto spec = specs + 12 * i;
    const char* prefix = asc::std::strstr(spec, "op:");
    auto filter = filters + 12 * i;
    asc::std::strcpy(filter, prefix == nullptr ? spec : prefix + 3);
    char* old = asc::std::strstr(filter, "old");
    if (old != nullptr) {
        asc::std::memcpy(old, "new", 3);
    }
}
```

## 关联API

- [本头文件的接口列表](asc_std_cstring.md)
