# `asc::std::operator!=`（array）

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

头文件路径为：`<asc/std/array>`。

只要一对对应元素不相等，就返回真。

## 函数原型

命名空间为 `asc::std`。

```cpp
template<class T, size_t Size>
constexpr bool operator!=(const array<T, Size>& left, const array<T, Size>& right);
```

## 参数说明

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `left` | 输入 | 比较的左操作数，比较不修改它。 |
| `right` | 输入 | 比较的右操作数，比较不修改它。 |

`T`是元素类型，`Size`是双方相同的元素数量。

## 返回值说明

结果类型为 `bool`。两个空数组之间该比较为假。

## 约束说明

比较使用元素的 `==` 运算。零长度数组没有需要访问的元素。

## 调用示例

### SIMD 编程

屏蔽一个指定分块。按行编号的 2 × 2 网格中，每个向量核负责一个分块。控制段用 `!=` 比较两组（行号，列号），再由向量函数把结果填入该块的 8 个掩码元素。启动 4 个核，输出为 32 字节对齐的 32 个 `unsigned`。当断点为 (0, 1) 时，各块的掩码值依次为 `[1, 0, 1, 1]`，每个值连续出现 8 次。

```cpp
#include <asc/std/array>
#include "c_api/asc_simd.h"

__simd_vf__ inline void fill_mask(__ubuf__ unsigned* dst, unsigned value)
{
    unsigned count = 8;
    vector_bool active = asc_update_mask_b32(count);
    vector_uint32_t values;
    asc_duplicate_scalar(values, value, active);
    asc_storealign(dst, values, active);
}

__global__ __vector__ void mask_tiles_outside(__gm__ unsigned* output, unsigned row, unsigned col)
{
    asc_init();
    const unsigned tile = block_idx;
    const asc::std::array<unsigned, 2> position{{tile / 2, tile % 2}};
    const asc::std::array<unsigned, 2> checkpoint{{row, col}};
    __ubuf__ unsigned local_mask[8];
    fill_mask(local_mask, position != checkpoint ? 1u : 0u);
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + tile * 8, local_mask, sizeof(local_mask));
    asc_sync();
}
```

### SIMT 编程

检测相邻像素的颜色变化。输入按 RGB 交错存储，共有 `3 × count` 个通道值，每个线程在输出中写一个边界标记。第一个像素开始新段，后续像素与上一像素任一通道不同便开始新段。三个像素为红、红、绿时输出 `[1, 0, 1]`。

按一维网格启动至少 `count` 个线程，输入和输出使用独立缓冲区。

```cpp
#include <asc/std/array>

__global__ void pixel_boundaries(const unsigned* input, unsigned* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    if (i == 0) {
        output[i] = 1;
        return;
    }
    const unsigned* p = input + 3 * i;
    const asc::std::array<unsigned, 3> previous{{p[-3], p[-2], p[-1]}};
    const asc::std::array<unsigned, 3> current{{p[0], p[1], p[2]}};
    output[i] = current != previous;
}
```

## 相关比较接口

其他类型的同名比较运算符见 [variant](../../utilities/asc_std_variant/operator_not_equal.md)、[string_view](../../strings/asc_std_string_view/operator_not_equal.md)、[optional](../../utilities/asc_std_optional/operator_not_equal.md)、[scoped_allocator](../../memory_management/asc_std_scoped_allocator/operator_not_equal.md)、[complex](../../numerics/asc_std_complex/operator_not_equal.md)、[philox_engine](../../numerics/asc_std_random/philox_engine_operator_not_equal.md)、[uniform_real_distribution](../../numerics/asc_std_random/uniform_real_distribution_operator_not_equal.md)、[uniform_real_distribution_param_type](../../numerics/asc_std_random/uniform_real_distribution_param_type_operator_not_equal.md)。
