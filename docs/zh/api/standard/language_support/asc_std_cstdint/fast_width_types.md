# 快速整数类型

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

头文件为 `<asc/std/cstdint>`。

每一对类型至少提供所标示的位宽。fast 类型由目标实现选择，适合在满足宽度下进行快速整数运算；类型名称并不保证在每个具体 Kernel 中都最快。

## 声明

这些是类型别名。直接使用带 asc::std:: 限定的名称声明变量或作为模板实参。

`asc::std::int_fast8_t`, `asc::std::uint_fast8_t`, `asc::std::int_fast16_t`, `asc::std::uint_fast16_t`, `asc::std::int_fast32_t`, `asc::std::uint_fast32_t`, `asc::std::int_fast64_t`, `asc::std::uint_fast64_t`

## 约束说明

后缀表示最低位宽。若需要精确的存储宽度，请选用对应的 intN_t 或 uintN_t。不同名称可能指向同一种底层整数类型。

## 调用示例

### SIMT 编程：计算局部通道能量

使用一维网格覆盖 `count` 个任务，每个有效线程负责一项。每四个 int8 通道求平方和。局部计算用 `int_fast32_t` 和 `uint_fast32_t`，输出仍用精确宽度 `uint32_t`，保持张量布局。平方和最多为 65536。输入为 `4 × count` 项，组 `[-128,-128,-128,-128]` 和 `[0,1,-2,3]` 得到 `[65536,14]`。

```cpp
#include <asc/std/cstdint>

__global__ void energy_of_four(const asc::std::int8_t* channels, asc::std::uint32_t* energy, unsigned count)
{
    const auto i = static_cast<asc::std::uint64_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    asc::std::uint_fast32_t sum = 0;
    for (unsigned c = 0; c < 4; ++c) {
        const asc::std::int_fast32_t sample = channels[4 * i + c];
        sum += static_cast<asc::std::uint_fast32_t>(sample * sample);
    }
    energy[i] = static_cast<asc::std::uint32_t>(sum);
}
```

## 关联API

- [本头文件的接口列表](asc_std_cstdint.md)
