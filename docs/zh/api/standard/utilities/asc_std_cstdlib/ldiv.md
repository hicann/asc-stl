# asc::std::ldiv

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

头文件路径为：`<asc/std/cstdlib>`。

`asc::std::ldiv`同时计算整数商和余数并返回对应结果结构。

标准语义参考：[cppreference `cstdlib`](https://en.cppreference.com/w/cpp/header/cstdlib)。

## 函数原型

```cpp
namespace asc::std {
constexpr ldiv_t ldiv(long numerator, long denominator) noexcept;
} // namespace asc::std
```

## 参数说明

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `numerator` | 输入 | `long` 类型的被除数。 |
| `denominator` | 输入 | `long` 类型的除数。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `ldiv_t` | `quot` 保存商，`rem` 保存余数，两者均为 `long`。 |

## 约束说明

除数必须非零，商必须能用结果类型表示。开启断言时，零除数和有符号最小值除以 `-1` 会触发诊断。关闭断言时，零除数仍按 `1` 处理。

## 调用示例

### SIMT · 拆分毫秒时间戳

输入是相对于本批开始的非负毫秒数，输出整秒和剩余毫秒。一维网格每线程处理一项。对输入 `[9, 999, 1000, 2504]`，连续输出 `[0, 9, 0, 999, 1, 0, 2, 504]`。

```cpp
#include <asc/std/cstdlib>
#include <asc/std/cstddef>

__global__ void split_timestamps(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const long position = input[i];
    const asc::std::ldiv_t location = asc::std::ldiv(position, 1000L);
    output[2 * i] = static_cast<int>(location.quot);
    output[2 * i + 1] = static_cast<int>(location.rem);
}
```

## 关联API

- [本头文件的接口列表](asc_std_cstdlib.md)
