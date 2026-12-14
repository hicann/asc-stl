# asc::std::uint64_t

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

`asc::std::uint64_t`是恰好 64 位的无符号整数，可表示从 `0` 到 `18446744073709551615` 的值。

标准语义参考：[cppreference `cstdint`](https://en.cppreference.com/w/cpp/header/cstdint)。

## 声明

该类型由平台stdint.h导入，保持其宽度和符号属性。

```cpp
namespace asc::std {
using ::uint64_t;
}
```

## 约束说明

此别名要求平台提供恰好 64 位的整数类型。选用最小宽度类型 `uint_least64_t` 时，实际宽度可以更大。

## 调用示例

### SIMT 编程：拼接特征键

使用一维网格覆盖 `count` 个任务，每个有效线程负责一项。按 `[批号,特征号]` 读取 `2 × count` 个 32 位无符号整数。批号先提升到 `uint64_t` 再左移 32 位，两部分合成可排序的 64 位键。`[1,0]`、`[0,9]`、`[UINT32_MAX,UINT32_MAX]` 分别得到 `4294967296`、`9`、`UINT64_MAX`。

```cpp
#include <asc/std/cstdint>

__global__ void pack_feature_keys(const asc::std::uint32_t* id_pairs, asc::std::uint64_t* keys, unsigned count)
{
    const auto i = static_cast<asc::std::uint64_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const auto pair = id_pairs + 2 * i;
    keys[i] = (static_cast<asc::std::uint64_t>(pair[0]) << 32) | pair[1];
}
```

## 关联API

- [本头文件的接口列表](asc_std_cstdint.md)
