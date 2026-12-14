# asc::std::cref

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

`asc::std::cref`创建指向常量对象的引用包装器。

标准语义参考：[cppreference `functional`](https://en.cppreference.com/w/cpp/header/functional)。

## 函数原型

### 原型1

```cpp
namespace asc::std {
template<class T> [[nodiscard]] constexpr reference_wrapper<const T> cref(const T& value) noexcept;
} // namespace asc::std
```

### 原型2

```cpp
namespace asc::std {
template<class T> [[nodiscard]] constexpr reference_wrapper<const T> cref(reference_wrapper<T> value) noexcept;
} // namespace asc::std
```

## 参数说明

### 原型1的参数

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `T` | 被包装对象的类型；包装后以const T形式访问。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入 | 被包装的常量左值对象；返回指向const T的引用包装器，对象生命周期须覆盖包装器使用期。 |

### 原型2的参数

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `T` | 被包装对象的类型；包装后以const T形式访问。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入 | 已有的`reference_wrapper<T>` 对象；返回指向同一目标的常量引用包装器。 |

## 返回值说明

| 适用原型 | 返回值类型 | 含义 |
| --- | --- | --- |
| 原型1 | `reference_wrapper<const T>` | 返回保存调用目标及所选参数的可调用对象或引用包装器。 |
| 原型2 | `reference_wrapper<const T>` | 返回保存调用目标及所选参数的可调用对象或引用包装器。 |

## 约束说明

- 支持标准可调用对象和成员指针形式。
- 返回的引用、指针或非拥有包装器不延长被引用对象的生命周期。使用时须保证该对象仍存活；对象销毁或其值存储生命周期结束后不得继续访问。

## 调用示例

### SIMT 编程：借用局部校准状态

包装器引用当前线程的局部数据，使用期间原对象一直有效。

```cpp
#include <asc/std/functional>

namespace functional_cref {
CANN_ASC_STL_API int apply(int x, int y)
{
    const auto baseline = asc::std::cref(y);
    return x - baseline.get();
}
}

__global__ void apply_cref(const int* input, const int* parameter, int* output, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i < count) {
        output[i] = functional_cref::apply(input[i], parameter[i]);
    }
}
```

### SIMD 编程：根据通道参数缩放特征块

控制代码对一个通道的两个整数参数施加本页的函数对象或适配器。生成的增益供该通道连续 8 个 float 共用。输入参数绝对值均不超过 32767。

```cpp
#include <asc/std/functional>

namespace functional_cref {
CANN_ASC_STL_API int apply(int x, int y)
{
    const auto baseline = asc::std::cref(y);
    return x - baseline.get();
}
}
#include "c_api/asc_simd.h"

__simd_vf__ inline void scale_cref_tile(__ubuf__ float* values, float gain)
{
    unsigned n = 8;
    vector_bool active = asc_update_mask_b32(n);
    vector_float x, scaled;
    asc_loadalign(x, values);
    asc_mul_scalar(scaled, x, gain, active);
    asc_storealign(values, scaled, active);
}

__global__ __vector__ void scale_cref_channels(__gm__ float* input, __gm__ int* controls,
                                           __gm__ float* output)
{
    asc_init();
    const unsigned tile = block_idx;
    const int x = controls[2 * tile];
    const int y = controls[2 * tile + 1];
    const float gain = static_cast<float>(functional_cref::apply(x, y));
    __ubuf__ float values[8];
    asc_copy_gm2ub(values, input + 8 * tile, sizeof(values));
    asc_sync_notify(PIPE_MTE2, PIPE_V, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_V, EVENT_ID0);
    scale_cref_tile(values, gain);
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 8 * tile, values, sizeof(values));
    asc_sync();
}
```

## 关联API

- [本头文件的接口列表](asc_std_functional.md)
