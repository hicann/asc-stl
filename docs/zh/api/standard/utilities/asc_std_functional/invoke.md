# asc::std::invoke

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

`asc::std::invoke`按标准INVOKE规则调用函数对象或成员指针。

标准语义参考：[cppreference `functional`](https://en.cppreference.com/w/cpp/header/functional)。

## 函数原型

```cpp
namespace asc::std {
template<class Fn, class ...Args> constexpr invoke_result_t<Fn, Args...> invoke(Fn&& function, Args&&... arguments) noexcept(is_nothrow_invocable_v<Fn, Args...>);
} // namespace asc::std
```

## 参数说明

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `Fn` | 被调用的函数、函数指针、成员指针或函数对象类型。 |
| `Args` | 传递给构造函数或可调用对象的实参类型列表。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `function` | 输入/输出 | 提供“按标准INVOKE规则调用函数对象或成员指针”使用的对象引用；被引用对象须在调用期间有效。 |
| `arguments` | 输入/输出 | 转发给对象构造或函数调用的实参列表。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `invoke_result_t<Fn, Args...>` | 返回函数对象按所选实参调用得到的结果。 |

## 约束说明

- 支持标准可调用对象和成员指针形式。

## 调用示例

### SIMT 编程：通过成员函数做零点校正

描述符保存量化零点。通过成员指针调用校正函数，将当前记录的零点从采样值中扣除。

```cpp
#include <asc/std/functional>

namespace functional_invoke {
struct Calibration {
    int zero;
    CANN_ASC_STL_API int center(int x) const noexcept { return x - zero; }
};

CANN_ASC_STL_API int apply(int x, int y)
{
    const Calibration channel{y};
    return asc::std::invoke(&Calibration::center, channel, x);
}
}

__global__ void apply_invoke(const int* input, const int* parameter, int* output, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i < count) {
        output[i] = functional_invoke::apply(input[i], parameter[i]);
    }
}
```

### SIMD 编程：根据通道参数缩放特征块

控制代码对一个通道的两个整数参数施加本页的函数对象或适配器。生成的增益供该通道连续 8 个 float 共用。输入参数绝对值均不超过 32767。

```cpp
#include <asc/std/functional>

namespace functional_invoke {
struct Calibration {
    int zero;
    CANN_ASC_STL_API int center(int x) const noexcept { return x - zero; }
};

CANN_ASC_STL_API int apply(int x, int y)
{
    const Calibration channel{y};
    return asc::std::invoke(&Calibration::center, channel, x);
}
}
#include "c_api/asc_simd.h"

__simd_vf__ inline void scale_invoke_tile(__ubuf__ float* values, float gain)
{
    unsigned n = 8;
    vector_bool active = asc_update_mask_b32(n);
    vector_float x, scaled;
    asc_loadalign(x, values);
    asc_mul_scalar(scaled, x, gain, active);
    asc_storealign(values, scaled, active);
}

__global__ __vector__ void scale_invoke_channels(__gm__ float* input, __gm__ int* controls,
                                           __gm__ float* output)
{
    asc_init();
    const unsigned tile = block_idx;
    const int x = controls[2 * tile];
    const int y = controls[2 * tile + 1];
    const float gain = static_cast<float>(functional_invoke::apply(x, y));
    __ubuf__ float values[8];
    asc_copy_gm2ub(values, input + 8 * tile, sizeof(values));
    asc_sync_notify(PIPE_MTE2, PIPE_V, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_V, EVENT_ID0);
    scale_invoke_tile(values, gain);
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 8 * tile, values, sizeof(values));
    asc_sync();
}
```

## 关联API

- [本头文件的接口列表](asc_std_functional.md)
