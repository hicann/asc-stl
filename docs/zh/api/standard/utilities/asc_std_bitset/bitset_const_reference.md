# asc::std::bitset::const_reference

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

头文件路径为：`<asc/std/bitset>`。

`asc::std::bitset::const_reference`标识只读元素引用类型。

标准语义参考：[cppreference `bitset`](https://en.cppreference.com/w/cpp/header/bitset)。

## 声明

所属类型：[`asc::std::bitset`](bitset.md)。

```cpp
// asc::std::bitset 类内的声明节选；模板形参和其他成员由所属类提供。
using const_reference = typename base::const_reference;
```

## 约束说明

- 所属bitset的位数Size在编译期固定，操作不进行动态分配。reference是可写位代理而非bool&，依赖原对象；const_reference是按值返回的bool。

## 调用示例

每线程读取一行两个无符号字，仅使用各字低 8 位，位 0 对应通道 0。用通道 0 的实际可用位更新请求中的对应位，再通过只读位集回读。 输入 (15,6)、(255,255)、(0,1) 得到 [0, 1, 1]。

```cpp
#include <asc/std/bitset>
#include <asc/std/cstddef>

__global__ void channels_bitset_const_reference(const unsigned* input, unsigned* output, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    using Channels = asc::std::bitset<8>;
    const Channels requested(input[2 * row]);
    const Channels available(input[2 * row + 1]);
    Channels selected = requested;
    Channels::reference first = selected[0];
    first = available[0];
    const Channels& committed = selected;
    Channels::const_reference bit = committed[0];
    output[row] = bit ? 1 : 0;
}
```

## 关联API

- [`asc::std::bitset`](bitset.md)
- [本头文件的接口列表](asc_std_bitset.md)
