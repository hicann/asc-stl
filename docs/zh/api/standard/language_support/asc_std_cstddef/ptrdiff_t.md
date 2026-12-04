# asc::std::ptrdiff_t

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

`asc::std::ptrdiff_t` 同一数组中的两个指针相减时使用的带符号整数结果类型。

标准语义参考：[cppreference `cstddef`](https://en.cppreference.com/w/cpp/header/cstddef)。

## 声明

```cpp
namespace asc::std {
using ::ptrdiff_t;
} // namespace asc::std
```

## 约束说明

指针可指向数组元素或尾后位置。相减结果按元素计数，并且必须能以 ptrdiff_t 表示。

## 调用示例

由一个 AI Core 将结果写入 `out`，输出缓冲区至少容纳 1 个 `int`。对同一数组的两个 int 指针做减法。ptrdiff_t 保存带符号的元素距离，从下标 3 到下标 1 是 −2。预期依次写入 `[-2]`。

```cpp
#include <asc/std/cstddef>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_ptrdiff_t(__gm__ int* out)
{
    int data[4] = {};
    s::ptrdiff_t distance = (data + 1) - (data + 3);
    out[0] = static_cast<int>(distance);
}
```

## 关联API

- [本头文件的接口列表](asc_std_cstddef.md)
