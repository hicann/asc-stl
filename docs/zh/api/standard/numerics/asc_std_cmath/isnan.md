# asc::std::isnan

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

头文件路径为：`<asc/std/cmath>`。

`asc::std::isnan`判断输入是否为NaN；浮点输入按相应类型分类，整数输入返回false。

不同类型的可用位置见各原型及约束说明。

标准语义参考：[cppreference `cmath`](https://en.cppreference.com/w/cpp/header/cmath)。

## 函数原型

各重载自C++17起提供。执行位置限定按下列原型分别说明；执行位置宏已省略。

### 原型1

```cpp
namespace asc::std {
[[nodiscard]] constexpr bool isnan(float x) noexcept;
}
```

可用位置：Host、AI Core SIMD编程、AI Core SIMT编程。

### 原型2

```cpp
namespace asc::std {
[[nodiscard]] constexpr bool isnan(double x) noexcept;
}
```

可用位置：Host、AI Core SIMD编程、AI Core SIMT编程。

### 原型3

```cpp
namespace asc::std {
[[nodiscard]] constexpr bool isnan(long double x) noexcept;
}
```

可用位置：Host。long double相关重载要求Host启用该类型支持。

### 原型4

```cpp
namespace asc::std {
[[nodiscard]] constexpr bool isnan(__float128 x) noexcept;
}
```

可用位置：Host；该声明要求启用Host扩展浮点类型支持。

### 原型5

```cpp
namespace asc::std {
template <class Tp, ::asc::std::enable_if_t<__is_extended_floating_point_v<Tp>, int> = 0>
[[nodiscard]] constexpr bool isnan(Tp x) noexcept;
}
```

可用位置：Host、AI Core SIMD编程、AI Core SIMT编程。扩展浮点模板仅在对应类型可用时参与；分类及符号查询的执行位置按本原型说明。

### 原型6

```cpp
namespace asc::std {
template <class Tp, ::asc::std::enable_if_t<is_integral_v<Tp>, int> = 0>
[[nodiscard]] constexpr bool isnan(Tp) noexcept;
}
```

可用位置：Host、AI Core SIMD编程、AI Core SIMT编程。

## 参数说明

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `Tp` | 数值类型；须满足对应原型中的整数、浮点或混合算术选择条件。 |

未命名的默认int模板形参用于重载选择，调用方无需提供。

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `x` | 输入 | 待判断是否为NaN的输入值（无量纲）。 |

## 返回值说明

返回类型按各原型确定（`bool`）。NaN返回true，其余返回false。

## 约束说明

- Host与Device实例化都要求目标支持所用类型；扩展浮点模板仅在相应类型已启用时参与。
- long double与__float128重载仅在对应Host类型支持已启用时提供，具体门控见各原型说明。

## 调用示例

### SIMT 编程：识别缺失样本

每个 SIMT 线程处理一项记录。 输入示例 [0, +∞, NaN]，输出约为 [0, 0, 1]。

```cpp
#include <asc/std/cmath>

__global__ void calculate_isnan(const float* input, float* output, unsigned count)
{
    using T = float;
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const T x = input[i];
    output[i] = static_cast<T>(asc::std::isnan(x));
}
```

### SIMD 编程：校准连续通道块

每个向量核读取一个通道系数，在控制代码中判定系数的类别或符号，将得到的实数增益应用到 8 个连续 float。

```cpp
#include <asc/std/cmath>
#include "c_api/asc_simd.h"

__simd_vf__ inline void scale_isnan_tile(__ubuf__ float* values, float gain)
{
    unsigned n = 8;
    vector_bool active = asc_update_mask_b32(n);
    vector_float x, scaled;
    asc_loadalign(x, values);
    asc_mul_scalar(scaled, x, gain, active);
    asc_storealign(values, scaled, active);
}

__global__ __vector__ void apply_isnan_gain(__gm__ float* input, __gm__ float* scales,
                                           __gm__ float* output)
{
    asc_init();
    const unsigned tile = block_idx;
    const float scale = scales[tile];
    const float gain = asc::std::isnan(scale) ? 0.0f : scale;
    __ubuf__ float values[8];
    asc_copy_gm2ub(values, input + 8 * tile, sizeof(values));
    asc_sync_notify(PIPE_MTE2, PIPE_V, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_V, EVENT_ID0);
    scale_isnan_tile(values, gain);
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 8 * tile, values, sizeof(values));
    asc_sync();
}
```

## 关联API

- [本头文件的接口列表](asc_std_cmath.md)
