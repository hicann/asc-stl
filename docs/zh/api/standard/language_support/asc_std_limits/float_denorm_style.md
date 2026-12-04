# asc::std::float_denorm_style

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

头文件路径为：`<asc/std/limits>`。

`asc::std::float_denorm_style`列出浮点类型的次正规数表示类别。

标准语义参考：[cppreference `limits`](https://en.cppreference.com/w/cpp/header/limits)。

## 声明

```cpp
namespace asc::std {
enum float_denorm_style {
    denorm_indeterminate = -1, denorm_absent = 0, denorm_present = 1
};
}
```

## 约束说明

- 这是含完整枚举值定义的非作用域枚举，枚举常量位于asc::std命名空间中。
- numeric_limits报告所查询类型的表示或舍入特征；枚举值本身不会改变硬件浮点状态。

## 调用示例

单核调用时，`out` 至少容纳 6 个 `int`。has_denorm 描述 float 是否能表示比最小正规正数还小的非零数。检查该类型报告的模式和两个常量的大小关系。再写出“不确定、没有、有次正规表示”三个枚举成员的编码 −1、0、1，并验证整数类型报告无次正规数。预期写入 `[1, 1, -1, 0, 1, 1]`。

```cpp
#include <asc/std/limits>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_limits_float_denorm_style(__gm__ int* out)
{
    const s::float_denorm_style mode = s::numeric_limits<float>::has_denorm;
    out[0] = mode == s::denorm_present;
    out[1] = s::numeric_limits<float>::denorm_min() < s::numeric_limits<float>::min();
    out[2] = static_cast<int>(s::denorm_indeterminate);
    out[3] = static_cast<int>(s::denorm_absent);
    out[4] = static_cast<int>(s::denorm_present);
    out[5] = s::numeric_limits<int>::has_denorm == s::denorm_absent;
}
```

## 关联API

- [本头文件的接口列表](asc_std_limits.md)
