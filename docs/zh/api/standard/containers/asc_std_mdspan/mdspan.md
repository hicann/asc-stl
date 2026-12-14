# asc::std::mdspan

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

头文件路径为：`<asc/std/mdspan>`。

`asc::std::mdspan`以非拥有方式关联多维数据句柄、维度、布局和访问器。

标准语义参考：[cppreference `mdspan`](https://en.cppreference.com/w/cpp/header/mdspan)。

## 声明

```cpp
namespace asc::std {
template<class Element, class Extents, class Layout = layout_right,
    class Accessor = default_accessor<Element>>
class mdspan;
}
```

## 约束说明

- `Element`须为非数组、非抽象类型，并与`Accessor::element_type`一致；`Extents`须为`extents`特化。
- `Layout`须为所选维度提供`mapping`类型；访问器决定数据句柄、引用和访问规则。
- C++17起提供一维`operator[]`及以`array`/`span`保存索引的访问形式；多参数`operator[]`仅在语言模式高于C++20且`__cpp_multidimensional_subscript >= 202110L`时开放。
- C++17和C++20可使用`operator()`扩展按逐维下标访问；该形式的下标数量须等于维数。
- 视图不取得存储所有权。访问期间存储须有效并覆盖布局映射及访问器要求的范围；带间隙的布局可需要多于逻辑元素数的存储。
- Host、AI Core SIMD编程和AI Core SIMT编程支持普通指针；其它地址空间和句柄的有效性由访问器约定。

## 调用示例

### SIMT

每个线程处理一个分块。每个分块为 2×3，物理行跨度为 4 个 int，末尾的 99 或 88 是填充，不能进入计算。取末列两项的和。 输入 [1,2,3,99,4,5,6,99], [10,20,30,88,40,50,60,88] 时输出 [9, 90]。

```cpp
#include <asc/std/mdspan>
#include <asc/std/cstddef>
#include <asc/std/array>
#include <asc/std/utility>

__global__ void tensor_mdspan(const int* input, int* output, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    using Shape = asc::std::extents<int, 2, 3>;
    using View = asc::std::mdspan<const int, Shape, asc::std::layout_stride>;
    const asc::std::array<int, 2> strides{{4, 1}};
    const View::mapping_type pitch(Shape{}, strides);
    const View tile(input + 8 * row, pitch);
    output[row] = tile(0, 2) + tile(1, 2);
}
```

### SIMD

每核读取 GM 中两行的末通道，在一个 2×1 局部视图中求和，然后广播给 8 个分片。输入的物理行跨度为 4；两行末通道为 3 和 6 时输出 8 个 9。输出按 32 字节对齐。

```cpp
#include <asc/std/mdspan>
#include <asc/std/cstddef>
#include "c_api/asc_simd.h"

__simd_vf__ inline void fill_channel_sum(__ubuf__ int* dst, int sum)
{
    unsigned lanes = 8;
    vector_bool mask = asc_update_mask_b32(lanes);
    vector_int32_t value;
    asc_duplicate_scalar(value, sum, mask);
    asc_storealign(dst, value, mask);
}

__global__ __vector__ void publish_channel_sum(__gm__ int* input, __gm__ int* output, unsigned count)
{
    asc_init();
    const auto row = static_cast<asc::std::size_t>(block_idx);
    if (row >= count) {
        return;
    }
    const int channels[] = {input[8 * row + 2], input[8 * row + 6]};
    const asc::std::mdspan<const int, asc::std::extents<int, 2, 1>> view(channels);
    __ubuf__ int sums[8];
    fill_channel_sum(sums, view(0, 0) + view(1, 0));
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 8 * row, sums, sizeof(sums));
    asc_sync();
}
```

## 关联API

- [本头文件的接口列表](asc_std_mdspan.md)

[完整使用示例](../../../../../../examples/standard/mdspan_matrix/README.md)。
