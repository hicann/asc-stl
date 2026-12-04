# asc::std::size_t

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

头文件路径为：`<asc/std/cstddef>`、`<asc/std/cuchar>`、`<asc/std/cwchar>`。

`asc::std::size_t` sizeof 的无符号整数结果类型，表示对象占用的字节数。

标准语义参考：[cppreference `cstddef`](https://en.cppreference.com/w/cpp/header/cstddef)。

## 声明

```cpp
namespace asc::std {
using ::size_t;
} // namespace asc::std
```

此原型对应头文件：`<asc/std/cstddef>`、`<asc/std/cuchar>`、`<asc/std/cwchar>`。

## 约束说明

从更宽的类型或带符号值转换前，应检查值能否用 size_t 表示。底层整数类型由目标平台决定。

## 调用示例

由一个 AI Core 将结果写入 `out`，输出缓冲区至少容纳 1 个 `int`。sizeof 返回以字节为单位的无符号大小。数组总大小除以一个 int 的大小，得到三个元素，存入 size_t。预期依次写入 `[3]`。

```cpp
#include <asc/std/cstddef>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_size_t(__gm__ int* out)
{
    int data[3] = {};
    s::size_t count = sizeof(data) / sizeof(data[0]);
    out[0] = static_cast<int>(count);
}
```

## 关联API

- [本头文件的接口列表](asc_std_cstddef.md)
