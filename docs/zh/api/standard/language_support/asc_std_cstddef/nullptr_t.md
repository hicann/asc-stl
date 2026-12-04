# asc::std::nullptr_t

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

头文件路径为：`<asc/std/cstddef>`。

`asc::std::nullptr_t` 空指针字面量 nullptr 的类型，可以转换为空对象指针或空成员指针。

标准语义参考：[cppreference `cstddef`](https://en.cppreference.com/w/cpp/header/cstddef)。

## 声明

```cpp
namespace asc::std {
using nullptr_t = decltype(nullptr);
} // namespace asc::std
```

## 约束说明

该类型本身不是指针类型；转换后得到目标指针类型的空值。

## 调用示例

由一个 AI Core 将结果写入 `out`，输出缓冲区至少容纳 1 个 `int`。nullptr_t 可保存 nullptr，并转换成空 int 指针。比较得到 true，写入 1。预期依次写入 `[1]`。

```cpp
#include <asc/std/cstddef>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_nullptr_t(__gm__ int* out)
{
    s::nullptr_t empty = nullptr;
    int* ptr = empty;
    out[0] = ptr == nullptr;
}
```

## 关联API

- [本头文件的接口列表](asc_std_cstddef.md)
