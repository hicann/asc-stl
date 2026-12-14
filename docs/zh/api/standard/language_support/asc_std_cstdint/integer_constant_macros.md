# 整数常量构造宏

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

`INTN_C`、`UINTN_C`（N 取 8、16、32 或 64） 将字面量构造成对应最小宽度整数类型经过整数提升后的常量表达式；INTMAX_C、UINTMAX_C 使用最大宽度类型。较小的无符号类型经过提升后，结果类型也可能为 int。

## 声明

每个宏接受一个可用相应类型表示的无后缀整数字面量，例如 INT16_C(0x1234)。

`INT8_C`, `UINT8_C`, `INT16_C`, `UINT16_C`, `INT32_C`, `UINT32_C`, `INT64_C`, `UINT64_C`, `INTMAX_C`, `UINTMAX_C`

## 约束说明

参数应是单个无后缀整数字面量，不能传变量或任意表达式。需要负常量时，在宏调用外使用负号，例如 `-INT32_C(7)`。

## 调用示例

### SIMT 编程：提取 48 位时钟

使用一维网格覆盖 `count` 个任务，每个有效线程负责一项。采样记录高 16 位保存设备号，低 48 位保存时钟计数。用 `UINT64_C` 构造能保留 48 位的无符号掩码，在编译期与目标整数模型匹配。输入 `0xABCD123456789ABC` 时，输出为 `0x123456789ABC`。宏名里的位宽对应最小宽度类型，实际表达式还受整数提升影响。

```cpp
#include <asc/std/cstdint>

__global__ void unpack_sample_clock(const asc::std::uint64_t* records, asc::std::uint64_t* clock_ticks, unsigned count)
{
    const auto i = static_cast<asc::std::uint64_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    constexpr auto clock_mask = UINT64_C(0x0000ffffffffffff);
    clock_ticks[i] = records[i] & clock_mask;
}
```

## 关联API

- [本头文件的接口列表](asc_std_cstdint.md)
