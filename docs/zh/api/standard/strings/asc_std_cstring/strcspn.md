# asc::std::strcspn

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

`asc::std::strcspn`统计起始位置连续不属于给定字符集合的长度。

标准语义参考：[cppreference `cstring`](https://en.cppreference.com/w/cpp/header/cstring)。

## 函数原型

```cpp
namespace asc::std {
[[nodiscard]] constexpr size_t strcspn(const char* value, const char* rejected) noexcept;
}
```

## 参数说明

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入 | 被统计的窄字符串首地址，以空字符结尾。 |
| `rejected` | 输入 | 拒绝字符集合，以空字符结尾的窄字符串；起始连续字符中不属于该集合者方计入长度。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `size_t` | 从 `value` 开头连续不在 `rejected` 中的字符个数。 |

## 约束说明

- 字符串输入须为有效的非空指针，允许指向空字符串。开启库断言时检查空指针。调用方仍须保证终止字符和存储范围有效。
- 在Host侧和AI Core SIMT编程中使用普通指针。
- AI Core SIMD编程中使用local或generic地址空间的普通指针。
- value 和 rejected 均为零终止字符串。返回值是首个被拒字符之前的长度；如果找不到任何被拒字符，返回整个字符串的长度。

## 调用示例

### SIMT 编程：查找标签字段的结束位置

使用一维网格覆盖 `count` 条记录，每个有效线程处理一条。每个 8 字节槽内存一条零终止记录。冒号或逗号结束首字段。将遇到第一个分隔符前的字节数写入输出；没有分隔符时就是整串长度。`["x:4",",a","depth",""]` 得到 `[1,0,5,0]`。

```cpp
#include <asc/std/cstring>

__global__ void field_prefix_bytes(const char* records, unsigned* prefix_lengths, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const auto text = records + 8 * i;
    prefix_lengths[i] = static_cast<unsigned>(asc::std::strcspn(text, ":,"));
}
```

## 关联API

- [本头文件的接口列表](asc_std_cstring.md)
