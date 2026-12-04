# asc::std::max_align_t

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

`asc::std::max_align_t` 是一种类型，其对齐要求至少和任何标量类型一样严格。

标准语义参考：[cppreference `cstddef`](https://en.cppreference.com/w/cpp/header/cstddef)。

## 声明

```cpp
namespace asc::std {
using ::max_align_t;
} // namespace asc::std
```

## 约束说明

显式使用 alignas 指定更强对齐的类型可能需要单独处理。

## 调用示例

由一个 AI Core 将结果写入 `out`，输出缓冲区至少容纳 2 个 `int`。用 alignof 查询类型需要的地址对齐。`max_align_t` 的对齐至少满足 int 和 double，两项比较都成立。预期依次写入 `[1, 1]`。

```cpp
#include <asc/std/cstddef>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_max_align_t(__gm__ int* out)
{
    out[0] = alignof(s::max_align_t) >= alignof(int);
    out[1] = alignof(s::max_align_t) >= alignof(double);
}
```

## 关联API

- [本头文件的接口列表](asc_std_cstddef.md)
