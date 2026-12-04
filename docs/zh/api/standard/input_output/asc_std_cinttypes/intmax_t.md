# asc::std::intmax_t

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

可包含 `<asc/std/cinttypes>` 或 `<asc/std/cstdint>`。

`asc::std::intmax_t` 可以表示目标上任何标准有符号整数类型的值。950PR 使用 `long`。

## 声明

当前目标编译器给出该类型的底层整数类型。

```cpp
namespace asc::std {
using intmax_t = __INTMAX_TYPE__;
}
```

## 约束说明

intmax_t 为有符号整数，避免执行无法用该类型表示的加、减、乘或商。

## 调用示例

`out` 指向全局内存，可写入 2 个 `int`。有符号 intmax_t 可以保存 −1。−1 小于零，加 1 后恰好回到零。预期写入 `[1, 1]`。

```cpp
#include <asc/std/cinttypes>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_cinttypes_intmax_t(__gm__ int* out)
{
    using T = s::intmax_t;
    const T v = static_cast<T>(0) - static_cast<T>(1);
    out[0] = (v < 0);
    out[1] = (v + 1 == 0);
}
```

## 关联API

- [本头文件的接口列表](asc_std_cinttypes.md)
