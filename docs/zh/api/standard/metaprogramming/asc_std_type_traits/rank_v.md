# asc::std::rank_v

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

头文件路径为：`<asc/std/type_traits>`。

`asc::std::rank_v`取得数组类型的维度数量，以size_t变量模板形式提供结果。

标准语义参考：[cppreference `type_traits`](https://en.cppreference.com/w/cpp/header/type_traits)。

## 声明

以下声明摘要用公开特征类的`value`表示等价的常量值。

```cpp
namespace asc::std {
template<class T>
inline constexpr size_t rank_v = rank<T>::value;
} // namespace asc::std
```

## 约束说明

- 提供特征类和 _v辅助形式。

## 调用示例

### SIMT 编程：按静态形状展开记录索引

一维网格分摊左右输入。每个有效线程读取同一位置的两个数值，按示例中的类型规则写回该记录的结果。

```cpp
#include <asc/std/type_traits>

namespace traits_rank_v {
template<class T>
CANN_ASC_STL_API T evaluate(T x, T y)
{
    constexpr auto axes = asc::std::rank_v<T[2][3]>;
    return x * static_cast<T>(axes) + y;
}
}

__global__ void run_rank_v(const int* left, const int* right,
                          int* output, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i < count) {
        output[i] = traits_rank_v::evaluate(left[i], right[i]);
    }
}
```

### SIMD 编程：按二维块组织搬运

每核从索引表选择一行，直接搬运连续的 32 字节。输入需覆盖索引指向的数据块。

```cpp
#include <asc/std/type_traits>
#include "c_api/asc_simd.h"

__global__ __vector__ void transfer_rank_v(__gm__ float* input, __gm__ unsigned* offsets, __gm__ float* output)
{
    asc_init();
    const unsigned row = block_idx;
    using Tile = float[2][8];
    static_assert(asc::std::rank_v<Tile> == 2);
    const unsigned first = offsets[row] * asc::std::extent_v<Tile, 1>;
    __ubuf__ float values[8];
    asc_copy_gm2ub(values, input + first, sizeof(values));
    asc_sync_notify(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + row * 8, values, sizeof(values));
    asc_sync();
}
```

## 关联API

- [本头文件的接口列表](asc_std_type_traits.md)
