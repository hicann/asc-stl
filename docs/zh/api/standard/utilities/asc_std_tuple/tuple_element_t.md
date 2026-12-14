# asc::std::tuple_element_t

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

头文件路径为：`<asc/std/tuple>`。

`asc::std::tuple_element_t`取得给定索引处元素或备选项的类型。

标准语义参考：[cppreference `tuple`](https://en.cppreference.com/w/cpp/header/tuple)。

## 声明

```cpp
namespace asc::std {
template<size_t Index, class T> using tuple_element_t = typename tuple_element<Index, T>::type;
} // namespace asc::std
```

## 约束说明

- 这是编译期类型或大小查询；类型须满足对应tuple-like特征，索引须在元素范围内。

## 调用示例

### SIMT · 按字段类型读取量化偏移

以元组第一个字段的类型保存有符号偏移，再加到采样值上。 一维网格每线程处理一条。输入 `[[-2,12],[3,9]]` 得到 `[[10],[12]]`。

```cpp
#include <asc/std/tuple>
#include <asc/std/cstddef>

__global__ void tile_tuple_element_t(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int* row = input + 2 * i;
    using Fields = asc::std::tuple<int, unsigned>;
    const asc::std::tuple_element_t<0, Fields> bias = row[0];
    output[i] = row[1] + bias;
}
```

## 关联API

- [本头文件的接口列表](asc_std_tuple.md)
