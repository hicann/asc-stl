# asc::std::int64_t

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

`asc::std::int64_t`是恰好 64 位的有符号整数，可表示从 `-9223372036854775808` 到 `9223372036854775807` 的值。

标准语义参考：[cppreference `cstdint`](https://en.cppreference.com/w/cpp/header/cstdint)。

## 声明

该类型由平台stdint.h导入，保持其宽度和符号属性。

```cpp
namespace asc::std {
using ::int64_t;
}
```

## 约束说明

此别名要求平台提供恰好 64 位的整数类型。选用最小宽度类型 `int_least64_t` 时，实际宽度可以更大。

## 调用示例

### SIMT 编程：计算时间戳差

使用一维网格覆盖 `count` 个任务，每个有效线程负责一项。输入为 `count` 对 32 位无符号时间戳，每对先参考时刻、后观测时刻。先提升到 `int64_t`，使早于参考时刻的差值及大于 32 位有符号上限的正差都可表示。输入对 `[4294967295,0]`、`[0,4294967295]`、`[5,5]` 得到 `[-4294967295,4294967295,0]`。

```cpp
#include <asc/std/cstdint>

__global__ void timestamp_deltas(const asc::std::uint32_t* timestamp_pairs, asc::std::int64_t* delta, unsigned count)
{
    const auto i = static_cast<asc::std::uint64_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const auto pair = timestamp_pairs + 2 * i;
    delta[i] = static_cast<asc::std::int64_t>(pair[1]) - pair[0];
}
```

## 关联API

- [本头文件的接口列表](asc_std_cstdint.md)
