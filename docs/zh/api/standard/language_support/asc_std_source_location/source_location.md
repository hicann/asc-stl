# asc::std::source_location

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

`asc::std::source_location`保存调用点的文件、函数、行和列信息。

标准语义参考：[cppreference `source_location`](https://en.cppreference.com/w/cpp/header/source_location)。

## 声明

```cpp
namespace asc::std {
class source_location;
} // namespace asc::std
```

## 约束说明

默认构造时，两个名称都指向空字符串，行和列均为 0。调用 `current()` 可记录调用处的位置；编译器无法提供列号时，`column()` 返回 0。

## 调用示例

### SIMT · 记录非法分块长度的错误类型和位置

每个长度允许在 0 到 64 之间。每条记录写两个无符号整数。输入 `[8, -1, 65]` 写出 `(0, 0)`、`(1, 负长度分支行号)`、`(2, 超长分支行号)`。默认构造的位置标识通过校验的记录。使用一维网格覆盖 `count` 条记录，输入与各输出缓冲区独立。

```cpp
#include <asc/std/source_location>
#include <asc/std/cstddef>

__global__ void audit_extents(const int* values, unsigned* audit, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    struct Issue {
        unsigned code;
        asc::std::source_location where;
    };
    Issue issue{};
    if (values[i] < 0) {
        issue = {1, asc::std::source_location::current()};
    } else if (values[i] > 64) {
        issue = {2, asc::std::source_location::current()};
    }
    audit[2 * i] = issue.code;
    audit[2 * i + 1] = issue.where.line();
}
```

## 关联API

- [本头文件的接口列表](asc_std_source_location.md)
