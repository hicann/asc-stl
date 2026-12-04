# SIZE_MAX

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

头文件路径为：`<asc/std/cstdint>`。

`SIZE_MAX`给出 `size_t` 的可表示上限，以整数常量表达式提供。

标准语义参考：[cppreference `cstdint`](https://en.cppreference.com/w/cpp/header/cstdint)。

## 声明

本宏由平台头文件提供，公开头文件保留其拼写和值，不另造替代宏名。

```cpp
#include <asc/std/cstdint>
```

## 约束说明

计算缓冲区字节数时，若 `count > SIZE_MAX / sizeof(T)`，则 `count * sizeof(T)` 超出 `size_t` 的范围。

## 调用示例

`out` 指向能容纳 2 个 `int` 的全局内存。宏 SIZE_MAX 给出 size_t 的上限。该值是 size_t 的最大无符号大小。把 −1 转为 size_t 得到同一值，最大值加 1 后按无符号规则回到 0。预期写入 `[1, 1]`。

```cpp
#include <asc/std/cstdint>
#include <asc/std/cstddef>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_cstdint_size_max(__gm__ int* out)
{
    constexpr s::size_t high = SIZE_MAX;
    out[0] = high == static_cast<s::size_t>(-1);
    out[1] = static_cast<s::size_t>(high + 1u) == 0;
}
```

## 关联API

- [本头文件的接口列表](asc_std_cstdint.md)
