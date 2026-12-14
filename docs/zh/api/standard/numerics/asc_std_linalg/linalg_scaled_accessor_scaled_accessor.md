# asc::std::linalg::scaled_accessor::scaled_accessor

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

头文件路径为：`<asc/std/linalg>`。

`asc::std::linalg::scaled_accessor::scaled_accessor`按本页所列构造形态初始化`scaled_accessor`对象。

标准语义参考：[cppreference `linalg`](https://en.cppreference.com/w/cpp/header/linalg)。

## 函数原型

### 原型1

```cpp
constexpr scaled_accessor();
```

### 原型2

```cpp
constexpr scaled_accessor(const ScalingFactor& scale, const NestedAccessor& accessor);
```

### 原型3：转换构造

```cpp
template <class OtherScalingFactor, class OtherNestedAccessor,
    enable_if_t<is_constructible_v<NestedAccessor, const OtherNestedAccessor&> &&
            is_constructible_v<ScalingFactor, OtherScalingFactor> &&
            !is_convertible_v<OtherNestedAccessor, NestedAccessor>,
        int> = 0>
explicit constexpr scaled_accessor(
    const scaled_accessor<OtherScalingFactor, OtherNestedAccessor>& other);
```

```cpp
template <class OtherScalingFactor, class OtherNestedAccessor,
    enable_if_t<is_constructible_v<NestedAccessor, const OtherNestedAccessor&> &&
            is_constructible_v<ScalingFactor, OtherScalingFactor> &&
            is_convertible_v<OtherNestedAccessor, NestedAccessor>,
        int> = 0>
constexpr scaled_accessor(const scaled_accessor<OtherScalingFactor, OtherNestedAccessor>& other);
```

## 参数说明

### 原型1的参数

无参数。

### 原型2的参数

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `scale` | 输入 | 提供“按本页所列构造形态初始化`scaled_accessor`对象”使用的对象引用；被引用对象须在调用期间有效。 |
| `accessor` | 输入 | 提供“按本页所列构造形态初始化`scaled_accessor`对象”使用的对象引用；被引用对象须在调用期间有效。 |

### 原型3的参数

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `OtherScalingFactor` | 来源缩放因子的类型；须能构造当前缩放因子。 |
| `OtherNestedAccessor` | 来源访问器类型；须能转换为当前嵌套访问器类型。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `other` | 输入 | 构造来源对象；本对象由其对应成员或底层状态初始化，右值形式可移动该状态。 |

## 返回值说明

无返回值。

## 约束说明

- 转换构造仅在嵌套访问器可从const来源构造时参与；scaled_accessor还要求缩放因子可构造。嵌套访问器可隐式转换时构造不带explicit，否则必须显式构造。

- 对所依赖mdspan/accessor/缩放与共轭运算已交付的有效实例为Host、AI Core SIMD编程 和AI Core SIMT编程。

## 调用示例

### SIMT 编程：按记录读取校准通道增益

每个描述符包含四个实权重。取第三个权重的二倍缩放值作为通道增益。 每个线程用一个描述符的结果缩放该条记录的值。

```cpp
#include <asc/std/linalg>

__global__ void mix_scaled_accessor_scaled_accessor(const float* tables, const float* samples,
                              float* output, unsigned count)
{
    const auto chan = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (chan >= count) {
        return;
    }
    const float a = tables[4 * chan];
    const float b = tables[4 * chan + 1];
    const float c = tables[4 * chan + 2];
    const float d = tables[4 * chan + 3];
    float taps[] = {a, b, c, d};
    using Base = asc::std::default_accessor<float>;
    using Accessor = asc::std::linalg::scaled_accessor<float, Base>;
    Accessor accessor(2.0f, Base{});
    const float coefficient = accessor.access(taps, 2);
    output[chan] = samples[chan] * coefficient;
}
```

### SIMD 编程：为连续块复用校准通道增益

每个描述符包含四个实权重。取第三个权重的二倍缩放值作为通道增益。 一核读取一个通道的描述符，用相同系数在向量寄存器中缩放连续 8 个样本。

```cpp
#include <asc/std/linalg>
#include "c_api/asc_simd.h"

__simd_vf__ inline void scale_scaled_accessor_scaled_accessor_tile(__ubuf__ float* values, float gain)
{
    unsigned n = 8;
    vector_bool active = asc_update_mask_b32(n);
    vector_float x, scaled;
    asc_loadalign(x, values);
    asc_mul_scalar(scaled, x, gain, active);
    asc_storealign(values, scaled, active);
}

__global__ __vector__ void mix_scaled_accessor_scaled_accessor_tile(__gm__ float* input, __gm__ float* tables,
                                           __gm__ float* output)
{
    asc_init();
    const unsigned chan = block_idx;
    const float a = tables[4 * chan];
    const float b = tables[4 * chan + 1];
    const float c = tables[4 * chan + 2];
    const float d = tables[4 * chan + 3];
    float taps[] = {a, b, c, d};
    using Base = asc::std::default_accessor<float>;
    using Accessor = asc::std::linalg::scaled_accessor<float, Base>;
    Accessor accessor(2.0f, Base{});
    const float coefficient = accessor.access(taps, 2);
    __ubuf__ float values[8];
    asc_copy_gm2ub(values, input + 8 * chan, sizeof(values));
    asc_sync_notify(PIPE_MTE2, PIPE_V, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_V, EVENT_ID0);
    scale_scaled_accessor_scaled_accessor_tile(values, coefficient);
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 8 * chan, values, sizeof(values));
    asc_sync();
}
```

## 关联API

- [本头文件的接口列表](asc_std_linalg.md)
