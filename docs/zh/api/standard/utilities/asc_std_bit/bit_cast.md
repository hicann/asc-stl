# asc::std::bit_cast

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

头文件路径为：`<asc/std/bit>`。

`asc::std::bit_cast`在满足大小和可平凡复制约束时复制对象表示并得到目标类型值。

标准语义参考：[cppreference `bit`](https://en.cppreference.com/w/cpp/header/bit)。

## 函数原型

```cpp
namespace asc::std {
template<class To, class From> [[nodiscard]] constexpr To bit_cast(const From& fx) noexcept;
} // namespace asc::std
```

## 参数说明

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `To` | 位转换的目标类型；须可平凡复制且与来源类型大小相同。 |
| `From` | 位转换的来源类型；须可平凡复制且与目标类型大小相同。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `fx` | 输入 | 类型为 `const From&`。函数读取该对象的位，并以 `To` 类型返回这些位表示的值。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `To` | 返回对象表示相同、类型为目标类型的新值。 |

## 约束说明

- `To`与`From`须满足`sizeof(To) == sizeof(From)`且均为可平凡复制类型。
- 编译器提供`__builtin_bit_cast`时调用可用于常量表达式；否则经`memcpy`回退实现，此时`To`须可默认构造。
- 原型中的`constexpr`限定符取决于上述编译器能力。缺少该能力时仍可在运行期调用，包括`<asc/std/cmath>`和`<asc/std/complex>`依赖的浮点编解码；此时不要将这些调用用于`static_assert`。

## 调用示例

### SIMT 编程：为浮点数生成基数排序键

输入是有限的 32 位浮点数。一个线程读取一个浮点数的原始位模式，负数反转全部位，其他值翻转符号位。结果按无符号整数升序排序时，负数排在正数之前，负零排在正零之前。输入 `[-2, -0, +0, 2]` 的键为 `[0x3fffffff, 0x7fffffff, 0x80000000, 0xc0000000]`。

按一维网格启动至少 `count` 个线程。输入、输出使用独立缓冲区，超出任务数的线程直接返回。

```cpp
#include <asc/std/bit>
#include <asc/std/cstddef>

__global__ void float_sort_keys(const float* values, unsigned* keys, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const unsigned bits = asc::std::bit_cast<unsigned>(values[i]);
    const unsigned sign = 0x80000000u;
    keys[i] = (bits & sign) != 0 ? ~bits : bits ^ sign;
}
```

### SIMD 编程：用浮点位模式填充特征块

启动一核对应一个输出块，每块 8 个 `float`，输出起始地址按 32 字节对齐。Kernel 参数中的 32 位整数编码填充值的 IEEE 754 位模式。控制段将它还原为 `float`，向量函数广播到各位置，再从片上缓冲区写回。传入 `0x3f000000u` 时，每个输出元素都是 0.5。

```cpp
#include <asc/std/bit>
#include "c_api/asc_simd.h"

__simd_vf__ inline void fill_eight(__ubuf__ float* tile, float value)
{
    unsigned count = 8;
    vector_bool active = asc_update_mask_b32(count);
    vector_float values;
    asc_duplicate_scalar(values, value, active);
    asc_storealign(tile, values, active);
}

__global__ __vector__ void fill_tile_value(__gm__ float* output, unsigned pattern)
{
    asc_init();
    __ubuf__ float tile[8];
    const float value = asc::std::bit_cast<float>(pattern);
    fill_eight(tile, value);
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + block_idx * 8, tile, sizeof(tile));
    asc_sync();
}
```

## 关联API

- [本头文件的接口列表](asc_std_bit.md)
