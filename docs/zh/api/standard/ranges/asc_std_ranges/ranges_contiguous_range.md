# asc::std::ranges::contiguous_range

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

头文件路径为：`<asc/std/ranges>`。

`asc::std::ranges::contiguous_range`检查以下范围条件：满足random_access_range和contiguous_iterator，并且ranges::data返回指向`range_reference_t<T>`所引用元素的指针类型。

C++17中提供同名`inline constexpr bool`变量模板；启用concepts的C++20及以上提供原生concept。两种形式均可用于`static_assert`，C++17还可与`enable_if`配合使用。受约束模板参数、`requires`及约束偏序仍需要C++20语言支持。

标准语义参考：[cppreference `ranges`](https://en.cppreference.com/w/cpp/header/ranges)。

## 声明

C++17中本公开名称为inline constexpr bool变量模板，启用concepts的C++20中为原生concept。以下以同一公开名称查询其布尔值，不是重新声明该接口；satisfies_contiguous_range仅为示例查询名称。

```cpp
template<class T>
inline constexpr bool satisfies_contiguous_range = asc::std::ranges::contiguous_range<T>;
```

## 约束说明

- 满足random_access_range和contiguous_iterator，并且ranges::data返回指向`range_reference_t<T>`所引用元素的指针类型。
- C++17的同名布尔模板可用于static_assert或SFINAE；原生concept语法及约束归约需要相应C++20语言能力。
- 编译期条件成立仍要求使用者遵守迭代器有效期、复杂度及相应语义要求。

## 调用示例

### SIMT 编程：按范围能力选择行处理方式

每线程读取一条有四个物理槽的记录，长度裁至 [0,4]。 迭代器和借用视图均在行数据有效时使用。 取最后一个有效样本，空行写 0。 采用输入 [2,0,−4,3]、有效长度 3 时，输出为 -4。

```cpp
#include <asc/std/ranges>

namespace row_contiguous_range {
CANN_ASC_STL_API int reduce(int (&data)[4], unsigned length)
{
    using Row = asc::std::ranges::subrange<int*>;
    Row view(data, data + length);
    static_assert(asc::std::ranges::contiguous_range<Row>);
    return view.empty() ? 0 : view.begin()[length - 1];
}
}

__global__ void process_contiguous_range(const int* rows, const unsigned* sizes,
                            int* output, unsigned count)
{
    const auto row = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    int data[] = {rows[4 * row], rows[4 * row + 1], rows[4 * row + 2], rows[4 * row + 3]};
    const unsigned requested = sizes[row];
    output[row] = row_contiguous_range::reduce(data, requested < 4 ? requested : 4);
}
```

### SIMD 编程：按候选行索引搬运向量块

每个向量核有两个非负且有效的候选行号，均可用 int 表示。选择第二个候选，将源张量对应行的 8 个连续 float 搬到当前输出行。

```cpp
#include <asc/std/ranges>
#include "c_api/asc_simd.h"

__global__ __vector__ void gather_contiguous_range_tiles(__gm__ float* input, __gm__ unsigned* indices, __gm__ float* output)
{
    asc_init();
    constexpr asc::std::size_t width = 8;
    const asc::std::size_t row = block_idx;
    int order[] = {static_cast<int>(indices[2 * row]), static_cast<int>(indices[2 * row + 1])};
    using Row = asc::std::ranges::subrange<int*>;
    Row choices(order, order + 2);
    static_assert(asc::std::ranges::contiguous_range<Row>);
    const int selected = asc::std::ranges::data(choices)[1];
    const auto first = static_cast<asc::std::size_t>(selected) * width;
    __ubuf__ float values[width];
    asc_copy_gm2ub(values, input + first, sizeof(values));
    asc_sync_notify(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + row * width, values, sizeof(values));
    asc_sync();
}
```

## 关联API

- [本头文件的接口列表](asc_std_ranges.md)
