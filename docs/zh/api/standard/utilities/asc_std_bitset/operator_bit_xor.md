# asc::std::operator^（bitset重载）（函数模板）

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

`asc::std::operator^`返回两个等长位集合的按位异或结果。

标准语义参考：[cppreference `bitset`](https://en.cppreference.com/w/cpp/header/bitset)。

## 函数原型

```cpp
namespace asc::std {
template<size_t Size> bitset<Size> operator^(const bitset<Size>& lhs, const bitset<Size>& rhs) noexcept;
} // namespace asc::std
```

## 参数说明

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `Size` | 表示元素数量、维度、位宽或索引的类型或编译期值，具体由声明确定。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `lhs` | 输入 | 提供“查询两个等长位集合的按位异或结果”使用的对象引用；被引用对象须在调用期间有效。 |
| `rhs` | 输入 | 提供“查询两个等长位集合的按位异或结果”使用的对象引用；被引用对象须在调用期间有效。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `bitset<Size>` | 返回两个等长位集合的按位异或结果。 |

## 约束说明

- 所属bitset的位数Size在编译期固定，操作不进行动态分配。两个操作数须具有相同Size；二元按位操作逐位组合，不涉及构造来源状态。

## 调用示例

每线程读取一行两个无符号字，仅使用各字低 8 位，位 0 对应通道 0。输出两阶段之间使能状态发生变化的通道。 输入 (15,6)、(255,255)、(0,1) 得到 [9, 0, 1]。

```cpp
#include <asc/std/bitset>
#include <asc/std/cstddef>

__global__ void channels_operator_bit_xor(const unsigned* input, unsigned* output, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    using Channels = asc::std::bitset<8>;
    const Channels requested(input[2 * row]);
    const Channels available(input[2 * row + 1]);
    const Channels selected = requested ^ available;
    output[row] = selected.to_ulong();
}
```

## 关联API

- [本头文件的接口列表](asc_std_bitset.md)
