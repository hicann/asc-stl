# asc::std::ratio_greater_equal_v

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

头文件路径为：`<asc/std/ratio>`。

`asc::std::ratio_greater_equal_v`比较比例类型 `R1` 和 `R2` 的数值。满足 `R1 >= R2` 时为真。该布尔变量模板直接给出结果。

标准语义参考：[cppreference `ratio`](https://en.cppreference.com/w/cpp/header/ratio)。

## 声明

```cpp
namespace asc::std {
template<class R1, class R2> inline constexpr bool ratio_greater_equal_v = ratio_greater_equal<R1, R2>::value;
} // namespace asc::std
```

## 约束说明

传入两个 `ratio` 类型。比较使用约分后的分子和分母，因此 `ratio<2, 4>` 和 `ratio<1, 2>` 表示同一个数。

## 调用示例

### SIMT 编程：按采样周期选择校准表

两个输入表分别采用常规和备选校准方案。策略要求采样周期满足 source >= threshold 时选择备选表。这里的采样周期是 3/40 秒，阈值是 1/10 秒，故选择常规表。 一维网格覆盖实际元素数，尾部线程直接返回。

```cpp
#include <asc/std/ratio>

__global__ void apply_ratio_greater_equal_v(const float* standard, const float* alternative, float* output, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    using source = asc::std::ratio<3, 40>;
    using threshold = asc::std::ratio<1, 10>;
    constexpr bool use_alternative = asc::std::ratio_greater_equal_v<source, threshold>;
    output[i] = use_alternative ? alternative[i] : standard[i];
}
```

### SIMD 编程：按采样周期选择校准表的连续块处理

两个输入表分别采用常规和备选校准方案。策略要求采样周期满足 source >= threshold 时选择备选表。这里的采样周期是 3/40 秒，阈值是 1/10 秒，故选择常规表。 每核只搬运所选表的一个 32 字节块。

```cpp
#include <asc/std/ratio>
#include "c_api/asc_simd.h"

__global__ __vector__ void apply_ratio_greater_equal_v_tile(__gm__ float* standard, __gm__ float* alternative,
                                               __gm__ float* output)
{
    asc_init();
    using source = asc::std::ratio<3, 40>;
    using threshold = asc::std::ratio<1, 10>;
    constexpr bool use_alternative = asc::std::ratio_greater_equal_v<source, threshold>;
    const unsigned offset = 8 * block_idx;
    __gm__ float* input = use_alternative ? alternative : standard;
    __ubuf__ float values[8];
    asc_copy_gm2ub(values, input + offset, sizeof(values));
    asc_sync_notify(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + offset, values, sizeof(values));
    asc_sync();
}
```

## 关联API

- [本头文件的接口列表](asc_std_ratio.md)
