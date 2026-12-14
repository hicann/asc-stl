# asc::std::strict_weak_order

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

头文件路径为：`<asc/std/concepts>`。

判断二元条件可否用于给定的两种类型。用它表示严格弱序还需满足排序规则，例如任意值都不能排在自身之前。

标准语义参考：[cppreference `concepts`](https://en.cppreference.com/w/cpp/header/concepts)。

## 声明

C++17 中的变量模板

```cpp
namespace asc::std {
template <class R, class T, class U>
inline constexpr bool strict_weak_order = relation<R, T, U>;
}
```

C++20 中的概念

```cpp
namespace asc::std {
template <class R, class T, class U>
concept strict_weak_order = relation<R, T, U>;
}
```

R 是二元判定函数的类型，T、U 是元素类型。检查使用 (T,T)、(U,U)、(T,U)、(U,T) 作为实参时能否得到可用的布尔结果。

## 约束说明

- 语法条件为relation<R,T,U>；还要求严格关系非自反、传递，且由互不小于定义的等价关系满足传递性。编译器不自动证明这些数学性质。

## 调用示例

### SIMT 编程：按严格弱序选取候选

一维网格逐项处理两组整数数据。泛型处理函数在编译期检查其操作对该实例类型成立，内核写回每项计算结果。

```cpp
#include <asc/std/concepts>

namespace concept_strict_weak_order {
struct Less {
    CANN_ASC_STL_API bool operator()(int a, int b) const noexcept { return a < b; }
};

template<class T>
CANN_ASC_STL_API T select(T x, T y)
{
    static_assert(asc::std::strict_weak_order<Less, T, T>);
    return Less{}(x, y) ? x : y;
}
}

__global__ void apply_strict_weak_order(const int* left, const int* right,
                          int* result, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i < count) {
        result[i] = concept_strict_weak_order::select(left[i], right[i]);
    }
}
```

### SIMD 编程：根据通道描述符设置向量增益

控制代码从每个通道的两个元数据字段计算增益，将同一增益应用到连续的 8 个 float。上面的泛型类型条件同时约束描述符的计算。

```cpp
#include <asc/std/concepts>

namespace concept_strict_weak_order {
struct Less {
    CANN_ASC_STL_API bool operator()(int a, int b) const noexcept { return a < b; }
};

template<class T>
CANN_ASC_STL_API T select(T x, T y)
{
    static_assert(asc::std::strict_weak_order<Less, T, T>);
    return Less{}(x, y) ? x : y;
}
}
#include "c_api/asc_simd.h"

__simd_vf__ inline void scale_strict_weak_order_tile(__ubuf__ float* values, float gain)
{
    unsigned n = 8;
    vector_bool active = asc_update_mask_b32(n);
    vector_float x, scaled;
    asc_loadalign(x, values);
    asc_mul_scalar(scaled, x, gain, active);
    asc_storealign(values, scaled, active);
}

__global__ __vector__ void gate_strict_weak_order_tile(__gm__ float* input, __gm__ int* metadata,
                                           __gm__ float* output)
{
    asc_init();
    const unsigned tile = block_idx;
    const int first = metadata[2 * tile];
    const int second = metadata[2 * tile + 1];
    const float gain = static_cast<float>(concept_strict_weak_order::select(first, second));
    __ubuf__ float values[8];
    asc_copy_gm2ub(values, input + 8 * tile, sizeof(values));
    asc_sync_notify(PIPE_MTE2, PIPE_V, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_V, EVENT_ID0);
    scale_strict_weak_order_tile(values, gain);
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 8 * tile, values, sizeof(values));
    asc_sync();
}
```

## 关联API

- [本头文件的接口列表](asc_std_concepts.md)
