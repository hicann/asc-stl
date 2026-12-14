# asc::std::make_integer_sequence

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

头文件路径为：`<asc/std/utility>`。

`asc::std::make_integer_sequence`在编译期生成或保存整数索引序列类型。

标准语义参考：[cppreference `utility`](https://en.cppreference.com/w/cpp/header/utility)。

## 声明

`asc::std::make_integer_sequence<T, N>`等价于从0到N-1的`integer_sequence<T, ...>`；N为0时参数包为空。T必须为整数类型且N非负。

```cpp
using Sequence = asc::std::make_integer_sequence<int, 3>;
using Equivalent = asc::std::integer_sequence<int, 0, 1, 2>;
```

## 约束说明

- 提供完整的标准形式。

## 调用示例

### SIMT · 按编译期通道索引汇总采样

根据字段数生成 0、1、2 的索引序列，累加三个通道。 一维网格每线程处理一条。输入 `[[2,3,5],[1,4,7]]` 得到 `[[10],[12]]`。

```cpp
#include <asc/std/utility>
#include <asc/std/cstddef>

template<int... J>
CANN_ASC_STL_API int sum_make_integer_sequence(const int* row, asc::std::integer_sequence<int, J...>)
{
    return (0 + ... + row[J]);
}

__global__ void tile_utility_make_integer_sequence(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int* row = input + 3 * i;
    const auto selection = asc::std::make_integer_sequence<int, 3>{};
    output[i] = sum_make_integer_sequence(row, selection);
}
```

## 关联API

- [本头文件的接口列表](asc_std_utility.md)
