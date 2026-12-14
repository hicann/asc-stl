# asc::std::bitset::base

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

`asc::std::bitset::base`标识位集合采用的底层存储类型。

标准语义参考：[cppreference `bitset`](https://en.cppreference.com/w/cpp/header/bitset)。

## 声明

`asc::std::bitset<Size>::base`是当前实现公开的底层存储类型别名，具体类型属于实现细节，不应假定存在名为Bitset或Nwords的公共类型／参数。一般代码应使用bitset的公开成员。

```cpp
using Storage = asc::std::bitset<8>::base;
```

## 约束说明

- 所属bitset的位数Size在编译期固定，操作不进行动态分配。base是存储实现类型的公开别名；使用者通常通过bitset的公开成员操作位。

## 调用示例

每线程读取一行两个无符号字，仅使用各字低 8 位，位 0 对应通道 0。在编译期检查位集的基类关系，再统计可派发通道。 输入 (15,6)、(255,255)、(0,1) 得到 [2, 8, 0]。

```cpp
#include <asc/std/bitset>
#include <asc/std/cstddef>
#include <asc/std/type_traits>

__global__ void channels_bitset_base(const unsigned* input, unsigned* output, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    using Channels = asc::std::bitset<8>;
    const Channels requested(input[2 * row]);
    const Channels available(input[2 * row + 1]);
    Channels selected = requested & available;
    static_assert(asc::std::is_base_of_v<Channels::base, Channels>);
    output[row] = static_cast<unsigned>(selected.count());
}
```

## 关联API

- [本头文件的接口列表](asc_std_bitset.md)
