# `asc::std::operator==`（array）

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

返回两个数组的对应元素是否全部相等。

## 函数原型

命名空间为 `asc::std`。

```cpp
template<class T, size_t Size>
constexpr bool operator==(const array<T, Size>& left, const array<T, Size>& right);
```

## 参数说明

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `left` | 输入 | 比较的左操作数，比较不修改它。 |
| `right` | 输入 | 比较的右操作数，比较不修改它。 |

`T`是元素类型，`Size`是双方相同的元素数量。

## 返回值说明

结果类型为 `bool`。两个空数组相等。

## 约束说明

比较使用元素的 `==` 运算。零长度数组没有需要访问的元素。

## 调用示例

### SIMD：生成按块遮挡的掩码

每个核在控制段用 `operator==` 比较两个分块坐标，向量函数负责把比较结果填入整块掩码。

将 4 个数据块按两行两列排列，每块有 8 个 `float`。启动 4 个核，按行依次编号。每个核将本块的行号和列号存入 `position`，用 `position == selected` 判断两个坐标是否都匹配。匹配时，`asc_duplicate_scalar` 把整块填为 0，其余块填为 1。

`mask` 指向 32 字节对齐的输出缓冲区，按块编号连续存放 32 个 `float`。行、列下标从 0 开始。选中 `(0, 1)` 时，`mask[8]` 到 `mask[15]` 为 0，其余元素为 1。

```cpp
#include <asc/std/array>
#include "c_api/asc_simd.h"

constexpr unsigned tile_size = 8;

__simd_vf__ inline void fill_tile(__ubuf__ float* tile, float weight)
{
    unsigned count = tile_size;
    vector_bool active = asc_update_mask_b32(count);
    vector_float values;
    asc_duplicate_scalar(values, weight, active);
    asc_storealign(tile, values, active);
}

__global__ __vector__ void make_tile_mask(__gm__ float* mask, unsigned selected_row, unsigned selected_col)
{
    asc_init();
    constexpr unsigned tiles_per_row = 2;
    const unsigned tile = block_idx;
    const asc::std::array<unsigned, 2> position{{tile / tiles_per_row, tile % tiles_per_row}};
    const asc::std::array<unsigned, 2> selected{{selected_row, selected_col}};
    const float weight = (position == selected) ? 0.0f : 1.0f;

    __ubuf__ float local_mask[tile_size];
    fill_tile(local_mask, weight);
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(mask + tile * tile_size, local_mask, sizeof(local_mask));
    asc_sync();
}
```

### SIMT：按指定颜色生成像素掩码

每个线程读取一个像素的三个 `unsigned` 通道，与绿色 `[0, 255, 0]` 逐项比较。三个通道全部相同才写 1。`rgb` 有 `3 × pixels` 个元素，`mask` 有 `pixels` 个元素，启动的线程总数至少为 `pixels`。输入 `[0, 255, 0, 0, 254, 0]` 时，输出为 `[1, 0]`。

```cpp
#include <asc/std/array>

__global__ void mark_green_pixels(const unsigned* rgb, unsigned* mask, unsigned pixels)
{
    const unsigned pixel = blockIdx.x * blockDim.x + threadIdx.x;
    if (pixel >= pixels) {
        return;
    }
    const auto base = static_cast<asc::std::size_t>(pixel) * 3;
    const asc::std::array<unsigned, 3> color{{rgb[base], rgb[base + 1], rgb[base + 2]}};
    const asc::std::array<unsigned, 3> green{{0, 255, 0}};
    mask[pixel] = (color == green) ? 1u : 0u;
}
```

## 相关比较接口

其他类型的同名比较运算符见 [variant](../../utilities/asc_std_variant/operator_equal.md)、[string_view](../../strings/asc_std_string_view/operator_equal.md)、[optional](../../utilities/asc_std_optional/operator_equal.md)、[pair](../../utilities/asc_std_utility/pair_operator_equal.md)、[scoped_allocator](../../memory_management/asc_std_scoped_allocator/operator_equal.md)、[complex](../../numerics/asc_std_complex/operator_equal.md)、[philox_engine](../../numerics/asc_std_random/philox_engine_operator_equal.md)、[uniform_real_distribution](../../numerics/asc_std_random/uniform_real_distribution_operator_equal.md)、[uniform_real_distribution_param_type](../../numerics/asc_std_random/uniform_real_distribution_param_type_operator_equal.md)。
