# asc::std::fpclassify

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

`asc::std::fpclassify`判断浮点值属于零、次正规数、正规数、无穷大或NaN；Device侧适用范围以本页float与执行位置约束为准。

查询接口可用于各原型注明的执行位置；具体标量类型仍须由目标支持。

标准语义参考：[cppreference `cmath`](https://en.cppreference.com/w/cpp/header/cmath)。

## 函数原型

各重载自C++17起提供。执行位置限定按下列原型分别说明；执行位置宏已省略。

### 原型1

```cpp
namespace asc::std {
[[nodiscard]] constexpr int fpclassify(float x) noexcept;
}
```

可用位置：Host、AI Core SIMD编程、AI Core SIMT编程。

### 原型2

```cpp
namespace asc::std {
[[nodiscard]] constexpr int fpclassify(double x) noexcept;
}
```

可用位置：Host、AI Core SIMD编程、AI Core SIMT编程。

### 原型3

```cpp
namespace asc::std {
[[nodiscard]] constexpr int fpclassify(long double x) noexcept;
}
```

可用位置：Host。long double相关重载要求Host启用该类型支持。

### 原型4

```cpp
namespace asc::std {
template <class Tp, ::asc::std::enable_if_t<__is_extended_floating_point_v<Tp>, int> = 0>
[[nodiscard]] constexpr int fpclassify(Tp x) noexcept;
}
```

可用位置：Host、AI Core SIMD编程、AI Core SIMT编程。扩展浮点模板仅在对应类型可用时参与；分类及符号查询的执行位置按本原型说明。

### 原型5

```cpp
namespace asc::std {
template <class Tp, ::asc::std::enable_if_t<is_integral_v<Tp>, int> = 0>
[[nodiscard]] constexpr int fpclassify(Tp x) noexcept;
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
| `x` | 输入 | 待分类为FP_NAN、FP_INFINITE、FP_NORMAL、FP_SUBNORMAL或FP_ZERO之一的输入值（无量纲）。 |

## 返回值说明

返回类型按各原型确定（`int`）。返回FP_NAN、FP_INFINITE、FP_NORMAL、FP_SUBNORMAL或FP_ZERO分类常量。

## 约束说明

- 扩展类型是否可实例化取决于目标类型支持；普通超越函数以float计算再转换回原格式，整数舍入和相邻数的规则见本页专门说明。

- 提供float函数重载、求值类型别名、比较函数、nanf和分类宏。

## 调用示例

### SIMT 编程：分类导入的浮点载荷

每个 SIMT 线程处理一项记录。 输入示例 [0, +∞, NaN, 2, 1.4013e-45]，输出约为 [0, 0, 0, 1, 0]。

```cpp
#include <asc/std/cmath>

__global__ void calculate_fpclassify(const float* input, float* output, unsigned count)
{
    using T = float;
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const T x = input[i];
    output[i] = static_cast<T>(asc::std::fpclassify(x) == FP_NORMAL);
}
```

### SIMD 编程：校准连续通道块

每个向量核读取一个通道系数，在控制代码中判定系数的类别或符号，将得到的实数增益应用到 8 个连续 float。

```cpp
#include <asc/std/cmath>
#include "c_api/asc_simd.h"

__simd_vf__ inline void scale_fpclassify_tile(__ubuf__ float* values, float gain)
{
    unsigned n = 8;
    vector_bool active = asc_update_mask_b32(n);
    vector_float x, scaled;
    asc_loadalign(x, values);
    asc_mul_scalar(scaled, x, gain, active);
    asc_storealign(values, scaled, active);
}

__global__ __vector__ void apply_fpclassify_gain(__gm__ float* input, __gm__ float* scales,
                                           __gm__ float* output)
{
    asc_init();
    const unsigned tile = block_idx;
    const float scale = scales[tile];
    const float gain = asc::std::fpclassify(scale) == FP_NORMAL ? scale : 0.0f;
    __ubuf__ float values[8];
    asc_copy_gm2ub(values, input + 8 * tile, sizeof(values));
    asc_sync_notify(PIPE_MTE2, PIPE_V, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_V, EVENT_ID0);
    scale_fpclassify_tile(values, gain);
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 8 * tile, values, sizeof(values));
    asc_sync();
}
```

## 关联API

- [本头文件的接口列表](asc_std_cmath.md)
