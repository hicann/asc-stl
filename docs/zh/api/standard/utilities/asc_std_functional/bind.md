# asc::std::bind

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

头文件路径为：`<asc/std/functional>`。

`asc::std::bind`把函数对象与部分参数绑定为新可调用对象。

标准语义参考：[cppreference `functional`](https://en.cppreference.com/w/cpp/header/functional)。

## 函数原型

以下是调用形态摘要；返回对象的具体实现类型不作为调用方需要命名的公开类型。

```cpp
namespace asc::std {
template<class Fp, class... BoundArgs>
constexpr auto bind(Fp&& f, BoundArgs&&... bound_args);
}
```

```cpp
namespace asc::std {
template<class Rp, class Fp, class... BoundArgs>
constexpr auto bind(Fp&& f, BoundArgs&&... bound_args);
}
```

## 参数说明

### 原型1的参数

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `Fp` | 被保存或调用的函数对象类型；实际调用须接受对应实参。 |
| `BoundArgs` | 绑定时保存的实参类型列表；占位符在调用时由对应位置的实参替换。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `f` | 输入/输出 | 提供“把函数对象与部分参数绑定为新可调用对象”使用的对象引用；被引用对象须在调用期间有效。 |
| `bound_args` | 输入/输出 | 转发给对象构造或函数调用的实参列表。 |

### 原型2的参数

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `Rp` | 显式指定的绑定调用返回类型；绑定函数的调用结果须能按此类型返回。 |
| `Fp` | 被保存或调用的函数对象类型；实际调用须接受对应实参。 |
| `BoundArgs` | 绑定时保存的实参类型列表；占位符在调用时由对应位置的实参替换。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `f` | 输入/输出 | 提供“把函数对象与部分参数绑定为新可调用对象”使用的对象引用；被引用对象须在调用期间有效。 |
| `bound_args` | 输入/输出 | 转发给对象构造或函数调用的实参列表。 |

## 返回值说明

返回可调用对象，具体实现类型由头文件决定。默认形式推导目标调用结果；指定Rp的形式把调用结果转换为Rp。绑定对象保存衰减后的可调用目标与绑定参数，reference_wrapper参数仍借用原对象。

## 约束说明

- 支持标准可调用对象和成员指针形式。

## 调用示例

### SIMT 编程：预绑定通道校准参数

把当前通道的偏置绑定到加法，实际数据在调用时传入。

```cpp
#include <asc/std/functional>

namespace functional_bind {
CANN_ASC_STL_API int apply(int x, int y)
{
    auto add_bias = asc::std::bind(asc::std::plus<int>{}, asc::std::placeholders::_1, y);
    return add_bias(x);
}
}

__global__ void apply_bind(const int* input, const int* parameter, int* output, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i < count) {
        output[i] = functional_bind::apply(input[i], parameter[i]);
    }
}
```

### SIMD 编程：根据通道参数缩放特征块

控制代码对一个通道的两个整数参数施加本页的函数对象或适配器。生成的增益供该通道连续 8 个 float 共用。输入参数绝对值均不超过 32767。

```cpp
#include <asc/std/functional>

namespace functional_bind {
CANN_ASC_STL_API int apply(int x, int y)
{
    auto add_bias = asc::std::bind(asc::std::plus<int>{}, asc::std::placeholders::_1, y);
    return add_bias(x);
}
}
#include "c_api/asc_simd.h"

__simd_vf__ inline void scale_bind_tile(__ubuf__ float* values, float gain)
{
    unsigned n = 8;
    vector_bool active = asc_update_mask_b32(n);
    vector_float x, scaled;
    asc_loadalign(x, values);
    asc_mul_scalar(scaled, x, gain, active);
    asc_storealign(values, scaled, active);
}

__global__ __vector__ void scale_bind_channels(__gm__ float* input, __gm__ int* controls,
                                           __gm__ float* output)
{
    asc_init();
    const unsigned tile = block_idx;
    const int x = controls[2 * tile];
    const int y = controls[2 * tile + 1];
    const float gain = static_cast<float>(functional_bind::apply(x, y));
    __ubuf__ float values[8];
    asc_copy_gm2ub(values, input + 8 * tile, sizeof(values));
    asc_sync_notify(PIPE_MTE2, PIPE_V, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_V, EVENT_ID0);
    scale_bind_tile(values, gain);
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 8 * tile, values, sizeof(values));
    asc_sync();
}
```

## 关联API

- [本头文件的接口列表](asc_std_functional.md)
