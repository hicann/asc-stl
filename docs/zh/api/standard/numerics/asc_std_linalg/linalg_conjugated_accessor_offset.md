# asc::std::linalg::conjugated_accessor::offset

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

`asc::std::linalg::conjugated_accessor::offset`按映射结果移动底层数据句柄。

标准语义参考：[cppreference `linalg`](https://en.cppreference.com/w/cpp/header/linalg)。

## 函数原型

所属类型：[`asc::std::linalg::conjugated_accessor`](linalg_conjugated_accessor.md)。

```cpp
// asc::std::linalg::conjugated_accessor 类内的声明节选；模板形参和其他成员由所属类提供。
constexpr typename offset_policy::data_handle_type offset(data_handle_type pointer, size_t index) const noexcept;
```

## 参数说明

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `pointer` | 输入 | 待移动的底层数据句柄。 |
| `index` | 输入 | 句柄向前移动的元素个数。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `typename offset_policy::data_handle_type` | 返回经嵌套访问器前移index个元素后的数据句柄；默认访问器返回同一底层数组内的指针，存储须在使用句柄时保持有效。 |

## 约束说明

- 对所依赖mdspan/accessor/缩放与共轭运算已交付的有效实例为Host、AI Core SIMD编程 和AI Core SIMT编程。

## 调用示例

### SIMT 编程：按记录读取正交滤波系数

两个复数抽头按实部、虚部交错排列。提取第二个抽头的共轭虚部，作为正交混合权重。 每个线程用一个描述符的结果缩放该条记录的值。

```cpp
#include <asc/std/linalg>

__global__ void mix_conjugated_accessor_offset(const float* tables, const float* samples,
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
    using Complex = asc::std::complex<float>;
    Complex taps[] = {Complex(a, b), Complex(c, d)};
    using Base = asc::std::default_accessor<Complex>;
    using Accessor = asc::std::linalg::conjugated_accessor<Base>;
    Accessor accessor(Base{});
    auto start = accessor.offset(taps, 1);
    const float coefficient = accessor.access(start, 0).imag();
    output[chan] = samples[chan] * coefficient;
}
```

### SIMD 编程：为连续块复用正交滤波系数

两个复数抽头按实部、虚部交错排列。提取第二个抽头的共轭虚部，作为正交混合权重。 一核读取一个通道的描述符，用相同系数在向量寄存器中缩放连续 8 个样本。

```cpp
#include <asc/std/linalg>
#include "c_api/asc_simd.h"

__simd_vf__ inline void scale_conjugated_accessor_offset_tile(__ubuf__ float* values, float gain)
{
    unsigned n = 8;
    vector_bool active = asc_update_mask_b32(n);
    vector_float x, scaled;
    asc_loadalign(x, values);
    asc_mul_scalar(scaled, x, gain, active);
    asc_storealign(values, scaled, active);
}

__global__ __vector__ void mix_conjugated_accessor_offset_tile(__gm__ float* input, __gm__ float* tables,
                                           __gm__ float* output)
{
    asc_init();
    const unsigned chan = block_idx;
    const float a = tables[4 * chan];
    const float b = tables[4 * chan + 1];
    const float c = tables[4 * chan + 2];
    const float d = tables[4 * chan + 3];
    using Complex = asc::std::complex<float>;
    Complex taps[] = {Complex(a, b), Complex(c, d)};
    using Base = asc::std::default_accessor<Complex>;
    using Accessor = asc::std::linalg::conjugated_accessor<Base>;
    Accessor accessor(Base{});
    auto start = accessor.offset(taps, 1);
    const float coefficient = accessor.access(start, 0).imag();
    __ubuf__ float values[8];
    asc_copy_gm2ub(values, input + 8 * chan, sizeof(values));
    asc_sync_notify(PIPE_MTE2, PIPE_V, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_V, EVENT_ID0);
    scale_conjugated_accessor_offset_tile(values, coefficient);
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 8 * chan, values, sizeof(values));
    asc_sync();
}
```

## 关联API

- [`asc::std::linalg::conjugated_accessor`](linalg_conjugated_accessor.md)
- [本头文件的接口列表](asc_std_linalg.md)
