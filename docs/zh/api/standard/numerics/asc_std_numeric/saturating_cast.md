# asc::std::saturating_cast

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

头文件路径为：`<asc/std/numeric>`。

`asc::std::saturating_cast`将整数转换为目标整数类型；超出目标类型表示范围时，返回对应的最小值或最大值。

标准语义参考：[cppreference `numeric`](https://en.cppreference.com/w/cpp/header/numeric)。

## 函数原型

```cpp
namespace asc::std {
template<class U, class T> constexpr U saturating_cast(T value) noexcept;
} // namespace asc::std
```

## 参数说明

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `U` | 转换的目标整数类型。 |
| `T` | 待转换值的源整数类型。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入 | 待转换的整数值；结果超出目标类型U表示范围时被钳位到U的边界。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `U` | 返回按目标类型边界钳位后的整数结果。 |

## 约束说明

- 标准整数类型可使用`signed char`、`unsigned char`、`short`、`unsigned short`、`int`、`unsigned int`、`long`、`unsigned long`、`long long`和`unsigned long long`；不接受`bool`、普通`char`、`wchar_t`、`char8_t`、`char16_t`、`char32_t`及浮点类型。
- 源类型和目标类型均须满足上述整数类型要求；转换在目标类型范围内保留原值。
- 可在Host、AI Core SIMD编程和AI Core SIMT编程中调用；接口为`constexpr`且不抛出异常。

## 调用示例

### SIMT · 将滤波结果写入 8 位图像

滤波器输出 int，目标像素为 unsigned char。每线程处理一个元素，负数钳位到 0，超过 255 的值钳位到 255。输入 [-3, 0, 42, 255, 300] 得到 [0, 0, 42, 255, 255]。

按一维网格启动至少 `count` 个线程。输入与输出使用独立缓冲区。

```cpp
#include <asc/std/numeric>

__global__ void pack_pixels(const int* input, unsigned char* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    output[i] = asc::std::saturating_cast<unsigned char>(input[i]);
}
```

### SIMD · 用每行零点填充局部图像边界

输入是每行一个 int 类型的零点，输出为每行 32 个 8 位无符号边界像素。一个向量核负责一行，控制段用 saturating_cast 得到 0 到 255 的填充值。向量函数再将同一字节广播到整行。输出缓冲区按 32 字节对齐。输入零点 [-3, 127, 260] 对应三行 0、127、255，每个值重复 32 次。

启动 `count` 个向量核，输入与输出使用独立缓冲区。

```cpp
#include <asc/std/numeric>
#include "c_api/asc_simd.h"

__simd_vf__ inline void broadcast_pad(__ubuf__ unsigned char* dst, unsigned char pad)
{
    unsigned length = 32;
    vector_bool mask = asc_update_mask_b8(length);
    vector_uint8_t pixels;
    asc_duplicate_scalar(pixels, pad, mask);
    asc_storealign(dst, pixels, mask);
}

__global__ __vector__ void pad_with_zero_point(__gm__ int* input, __gm__ unsigned char* output, unsigned count)
{
    asc_init();
    const auto row = static_cast<asc::std::size_t>(block_idx);
    if (row >= count) {
        return;
    }
    const unsigned char pad = asc::std::saturating_cast<unsigned char>(input[row]);
    __ubuf__ unsigned char staging[32];
    broadcast_pad(staging, pad);
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 32 * row, staging, sizeof(staging));
    asc_sync();
}
```

## 关联API

- [本头文件的接口列表](asc_std_numeric.md)
