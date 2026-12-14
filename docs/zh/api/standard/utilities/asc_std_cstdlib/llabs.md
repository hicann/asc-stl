# asc::std::llabs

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

包含 `<asc/std/cstdlib>`。 `asc::std::llabs` 接收一个 `long long` 整数，返回同一类型的绝对值。

## 函数原型

```cpp
namespace asc::std {
constexpr long long llabs(long long value) noexcept;
} // namespace asc::std
```

## 参数说明

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入 | 待取绝对值的有符号整数值，类型为long long；为最小负值时结果无有效表示。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `long long` | 返回对应宽度有符号整数的绝对值。 |

## 约束说明

调用前排除 `long long` 的最小负数，因为其绝对值超出了 `long long` 的最大值。

## 调用示例

### SIMT · 计算 64 位采样时刻偏差

目标时钟已超过 32 位，输入为相对参考时刻的微秒偏移。输出绝对误差，输入范围为 ±10000。每线程处理一项，`[-15,0,8]` 得到 `[15,0,8]`。

```cpp
#include <asc/std/cstdlib>
#include <asc/std/cstddef>

__global__ void timestamp_jitter(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    constexpr long long reference = 5000000000LL;
    const long long observed = reference + input[i];
    output[i] = static_cast<int>(asc::std::llabs(observed - reference));
}
```

## 关联API

- [本头文件的接口列表](asc_std_cstdlib.md)
