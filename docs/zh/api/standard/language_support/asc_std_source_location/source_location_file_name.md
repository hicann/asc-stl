# asc::std::source_location::file_name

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

头文件路径为：`<asc/std/source_location>`。

`asc::std::source_location::file_name`返回源代码位置保存的文件名。

标准语义参考：[cppreference `source_location`](https://en.cppreference.com/w/cpp/header/source_location)。

## 函数原型

所属类型：[`asc::std::source_location`](source_location.md)。

```cpp
[[nodiscard]] constexpr const char* file_name() const noexcept;
```

## 参数说明

无参数。

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `const char *` | 返回保存的名称指针。其有效期由所指字符串的存储决定；显式传入 nullptr 时返回 nullptr。 |

## 约束说明

默认构造的名称指向空字符串。显式传入 nullptr 时，须先判空再读取字符。复制位置会复制指针值，调用方提供的字符串须在读取时有效。

## 调用示例

### SIMT · 在坏行记录中附上源码文件标识

诊断表为每条记录预留一个 32 位无符号整数。对负行号，写入当前源文件基本名的 FNV-1a 值，便于 Host 使用同一构建的文件表定位；其他记录写 0。如有哈希碰撞，文件表需要进一步消歧。使用一维网格覆盖 `count` 条记录，输入与各输出缓冲区独立。

```cpp
#include <asc/std/source_location>
#include <asc/std/cstddef>

CANN_ASC_STL_API constexpr unsigned basename_hash(const char* path)
{
    unsigned hash = 2166136261u;
    while (*path) {
        const char c = *path++;
        if (c == '/' || c == '\\') {
            hash = 2166136261u;
        } else {
            hash = (hash ^ static_cast<unsigned char>(c)) * 16777619u;
        }
    }
    return hash;
}

__global__ void tag_bad_rows(const int* values, unsigned* audit, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    constexpr auto site = asc::std::source_location::current();
    constexpr unsigned file_id = basename_hash(site.file_name());
    audit[i] = values[i] < 0 ? file_id : 0;
}
```

## 关联API

- [`asc::std::source_location`](source_location.md)
- [本头文件的接口列表](asc_std_source_location.md)
