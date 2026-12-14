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

### SIMT 编程 · 标记权重文件中的次正规数

输入为按本机字节序读出的 IEEE 754 binary32 权重位模式，每项占 32 位。每个线程检查一个权重，先按 `has_denorm` 确认 `float` 的表示类别，再检查指数是否为零且尾数是否非零。输入和标记输出各有 `count` 项，一维网格覆盖全部输入。

```cpp
#include <asc/std/cstddef>
#include <asc/std/cstdint>
#include <asc/std/limits>

__global__ void flag_subnormal_weights(const asc::std::uint32_t* bits, unsigned* flags, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    constexpr asc::std::float_denorm_style style = asc::std::numeric_limits<float>::has_denorm;
    static_assert(style == asc::std::denorm_present, "this kernel expects binary32 with subnormals");
    const auto magnitude = bits[i] & 0x7fffffffu;
    flags[i] = magnitude != 0 && magnitude < 0x00800000u;
}
```

输入 `[0x00000000, 0x00000001, 0x807fffff, 0x00800000]` 的标记为 `[0, 1, 1, 0]`。清除符号位后，负的次正规数也能识别。这个结果描述存储格式；特定算术指令对次正规数的处理取决于其指令语义。

## 关联API

- [本头文件的接口列表](asc_std_limits.md)
