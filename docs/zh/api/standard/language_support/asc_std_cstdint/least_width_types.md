# 最小宽度整数类型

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

每一对类型至少提供所标示的位宽，包含一个有符号类型和一个无符号类型。least 类型在满足宽度要求的整数类型中选择存储空间最小的一种。

## 声明

这些是类型别名。直接使用带 asc::std:: 限定的名称声明变量或作为模板实参。

`asc::std::int_least8_t`, `asc::std::uint_least8_t`, `asc::std::int_least16_t`, `asc::std::uint_least16_t`, `asc::std::int_least32_t`, `asc::std::uint_least32_t`, `asc::std::int_least64_t`, `asc::std::uint_least64_t`

## 约束说明

后缀表示最低位宽。若需要精确的存储宽度，请选用对应的 intN_t 或 uintN_t。不同名称可能指向同一种底层整数类型。

## 调用示例

### SIMT 编程：统计分块内的有效前缀

使用一维网格覆盖 `count` 个任务，每个有效线程负责一项。统计每个宽 300 的掩码行在行首连续有效的像素数。一个计数可能超过 255，选择至少能存 16 位的最小无符号整数类型作为输出元素。输入共 `300 × count` 项，输出按该目标 `sizeof(asc::std::uint_least16_t)` 分配 `count` 项。三行分别全部有效、前两项有效、首项无效时，输出为 `[300,2,0]`。

```cpp
#include <asc/std/cstdint>

__global__ void run_lengths(const asc::std::uint8_t* active, asc::std::uint_least16_t* lengths, unsigned count)
{
    const auto i = static_cast<asc::std::uint64_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    constexpr unsigned width = 300;
    const auto first = active + width * i;
    asc::std::uint_least16_t run = 0;
    while (run < width && first[run] != 0) {
        ++run;
    }
    lengths[i] = run;
}
```

## 关联API

- [本头文件的接口列表](asc_std_cstdint.md)
