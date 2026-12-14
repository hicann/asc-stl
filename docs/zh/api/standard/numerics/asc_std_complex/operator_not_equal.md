# `asc::std::operator!=`（complex）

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

头文件路径为：`<asc/std/complex>`。

相等比较实部和虚部；与标量比较时将标量视为虚部为零的复数。不等是相等的否定。

## 函数原型

以下声明适用于C++17和C++20：

```cpp
namespace asc::std {
template<class T>
constexpr bool operator!=(const complex<T>& left, const complex<T>& right) noexcept;
}
```

以下额外声明仅在C++17中提供：

```cpp
namespace asc::std {
template<class T>
constexpr bool operator!=(const complex<T>& left, const T& right) noexcept;
}
```

```cpp
namespace asc::std {
template<class T>
constexpr bool operator!=(const T& left, const complex<T>& right) noexcept;
}
```

C++20的反向或不等比较表达式通过语言的重写候选规则获得；不要把表达式可用性等同于同名显式函数声明存在。

## 参数说明

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `left` | 输入 | 比较的左操作数，比较不修改它。 |
| `right` | 输入 | 比较的右操作数，比较不修改它。 |

`T`是本产品支持的复数元素类型。

## 返回值说明

返回`bool`，比较关系成立时为`true`，否则为`false`。

## 约束说明

- 当前复数计算支持`float`。
- 不进行动态分配；NaN分量遵循浮点比较规则。

## 调用示例

### SIMT 编程：检测参考值变化

每个 SIMT 线程读一个由两个 float 组成的记录，只输出一个实数。 本例参考值为 1+i。

```cpp
#include <asc/std/complex>

__global__ void operator_not_equal_per_sample(const float* iq, float* output, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    using Complex = asc::std::complex<float>;
    const float in_phase = iq[2 * i];
    const float quadrature = iq[2 * i + 1];
    Complex x(in_phase, quadrature);
    const Complex reference(1.0f, 1.0f);
    const Complex adjusted(x != reference ? 1.0f : 0.0f);
    output[i] = adjusted.real();
}
```

### SIMD 编程：检测参考值变化并缩放通道

每个通道附带一组复校准系数。控制代码从通道的 I/Q 描述符和参考值 1+i 求出实值同相增益，对该通道连续 8 个实值输入执行一次向量缩放。

```cpp
#include <asc/std/complex>
#include "c_api/asc_simd.h"

__simd_vf__ inline void scale_operator_not_equal_tile(__ubuf__ float* values, float gain)
{
    unsigned n = 8;
    vector_bool active = asc_update_mask_b32(n);
    vector_float x, scaled;
    asc_loadalign(x, values);
    asc_mul_scalar(scaled, x, gain, active);
    asc_storealign(values, scaled, active);
}

__global__ __vector__ void operator_not_equal_channel(__gm__ float* input, __gm__ float* iq,
                                           __gm__ float* output)
{
    asc_init();
    const unsigned tile = block_idx;
    using Complex = asc::std::complex<float>;
    const float in_phase = iq[2 * tile];
    const float quadrature = iq[2 * tile + 1];
    Complex x(in_phase, quadrature);
    const Complex reference(1.0f, 1.0f);
    const Complex adjusted(x != reference ? 1.0f : 0.0f);
    const float gain = adjusted.real();
    __ubuf__ float values[8];
    asc_copy_gm2ub(values, input + 8 * tile, sizeof(values));
    asc_sync_notify(PIPE_MTE2, PIPE_V, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_V, EVENT_ID0);
    scale_operator_not_equal_tile(values, gain);
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 8 * tile, values, sizeof(values));
    asc_sync();
}
```

## 相关比较接口

原混合页面中的其他类型重载现分别收录于：[variant](../../utilities/asc_std_variant/operator_not_equal.md)、[array](../../containers/asc_std_array/operator_not_equal.md)、[string_view](../../strings/asc_std_string_view/operator_not_equal.md)、[optional](../../utilities/asc_std_optional/operator_not_equal.md)、[scoped_allocator](../../memory_management/asc_std_scoped_allocator/operator_not_equal.md)、[philox_engine](../asc_std_random/philox_engine_operator_not_equal.md)、[uniform_real_distribution](../asc_std_random/uniform_real_distribution_operator_not_equal.md)、[uniform_real_distribution_param_type](../asc_std_random/uniform_real_distribution_param_type_operator_not_equal.md)。
