# asc::std::abs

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

头文件路径为：`<asc/std/cmath>`、`<asc/std/complex>`、`<asc/std/cstdlib>`。

`asc::std::abs`返回参数的绝对值；Device侧适用范围以本页float与执行位置约束为准。

标准语义参考：[cppreference `cmath`](https://en.cppreference.com/w/cpp/header/cmath)。

## 函数原型

各重载自C++17起提供。执行位置限定按下列原型分别说明；执行位置宏已省略。

### 原型1

```cpp
namespace asc::std {
[[nodiscard]] constexpr float abs(float x) noexcept;
}
```

可用位置：Host、AI Core SIMD编程、AI Core SIMT编程。

### 原型2

```cpp
namespace asc::std {
[[nodiscard]] constexpr double abs(double x) noexcept;
}
```

可用位置：Host、AI Core SIMD编程、AI Core SIMT编程。

### 原型3

```cpp
namespace asc::std {
[[nodiscard]] constexpr long double abs(long double x) noexcept;
}
```

可用位置：Host。long double相关重载要求Host启用该类型支持。

### 原型4

```cpp
namespace asc::std {
template <class T>
[[nodiscard]] T abs(const complex<T>& value) noexcept;
}
```

可用位置：Host、AI Core SIMT编程。此复数重载需要包含`<asc/std/complex>`，ASC复数成分当前仅支持float。

### 标准整数重载

以下形式需包含`<asc/std/cstdlib>`，可用于Host及适用Device模式。

```cpp
namespace asc::std {
constexpr int abs(int value) noexcept;
}
```

```cpp
namespace asc::std {
constexpr long abs(long value) noexcept;
}
```

```cpp
namespace asc::std {
constexpr long long abs(long long value) noexcept;
}
```

## 参数说明

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `T` | 复数成分类型；ASC复数当前只支持float。 |

未命名的默认int模板形参用于重载选择，调用方无需提供。

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `x` | 输入 | 待求浮点绝对值的输入值（无量纲）。 |
| `value` | 输入 | 待求模（绝对值）的复数操作数，模为实部与虚部构成向量的长度。 |

## 返回值说明

返回类型按各原型确定（`float`、`double`、`long double`、`T`）。返回实数的绝对值或复数的模。

## 约束说明

- 提供整数重载及相应结果类型。
- 标准整数重载要求参数的绝对值可由返回类型表示，例如`abs(INT_MIN)`不满足该要求，行为无定义。
- 标量精度与执行位置按各原型确定；复数输入仅支持`complex<float>`。
- 接口可用性取决于相应的float数学能力。

## 调用示例

### SIMT 编程：绝对残差

每个 SIMT 线程处理一项记录。 输入示例 [-2, 0, 3]，输出约为 [2, 0, 3]。

```cpp
#include <asc/std/cmath>

__global__ void calculate_abs(const float* input, float* output, unsigned count)
{
    using T = float;
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const T x = input[i];
    output[i] = static_cast<T>(asc::std::abs(x));
}
```

### SIMD 编程：校准连续通道块

每个向量核读取一个通道系数，在控制代码中取其幅值，将得到的实数增益应用到 8 个连续 float。

```cpp
#include <asc/std/cmath>
#include "c_api/asc_simd.h"

__simd_vf__ inline void scale_abs_tile(__ubuf__ float* values, float gain)
{
    unsigned n = 8;
    vector_bool active = asc_update_mask_b32(n);
    vector_float x, scaled;
    asc_loadalign(x, values);
    asc_mul_scalar(scaled, x, gain, active);
    asc_storealign(values, scaled, active);
}

__global__ __vector__ void apply_abs_gain(__gm__ float* input, __gm__ float* scales,
                                           __gm__ float* output)
{
    asc_init();
    const unsigned tile = block_idx;
    const float scale = scales[tile];
    const float gain = asc::std::abs(scale);
    __ubuf__ float values[8];
    asc_copy_gm2ub(values, input + 8 * tile, sizeof(values));
    asc_sync_notify(PIPE_MTE2, PIPE_V, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_V, EVENT_ID0);
    scale_abs_tile(values, gain);
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 8 * tile, values, sizeof(values));
    asc_sync();
}
```

### SIMT 编程：提取包络

输入按实部、虚部交错存储。每个线程处理一个频点，写出以 float 表示的模。

```cpp
#include <asc/std/cmath>
#include <asc/std/complex>

__global__ void transform_iq_abs(const float* input, float* output, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const asc::std::complex<float> z(input[2 * i], input[2 * i + 1]);
    const auto result = asc::std::abs(z);
    output[i] = result;
}
```

## 关联API

- [本头文件的接口列表](asc_std_cmath.md)
