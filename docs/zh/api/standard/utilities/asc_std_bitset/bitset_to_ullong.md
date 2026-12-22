# asc::std::bitset::to_ullong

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

`asc::std::bitset::to_ullong` 将位集合转换为 `unsigned long long`。仅当 `Size` 和 `Width` 都不超过目标类型的位数时，该重载才参与重载决议。

标准语义参考：[cppreference `bitset`](https://en.cppreference.com/w/cpp/header/bitset)。

## 函数原型

以下为`bitset<Size>`类内声明。

```cpp
template<size_t Width = Size, enable_if_t<(Size <= sizeof(unsigned long long) * CHAR_BIT && Width <= sizeof(unsigned long long) * CHAR_BIT), int> = 0>
constexpr unsigned long long to_ullong() const noexcept;
```

## 参数说明

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `Width` | 默认值为所属bitset的Size，用于编译期检查目标整数位宽；正常调用无需显式指定。 |

无函数参数。

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `unsigned long long` | 返回位集合表示的无符号整数。 |

## 约束说明

- 默认Width等于Size，Size须不超过目标无符号整数类型的二进制位数；范围按位数限定，不是只看当前置位值。该子集不提供运行期overflow_error转换。

- Size为0时返回0，不受整数构造时输入值的影响。

## 调用示例

每线程读取一行两个无符号字，仅使用各字低 8 位，位 0 对应通道 0。将最终的八位使能字转为无符号整数再写入描述符。 输入 (15,6)、(255,255)、(0,1) 得到 [6, 255, 0]。

```cpp
#include <asc/std/bitset>
#include <asc/std/cstddef>

__global__ void channels_bitset_to_ullong(const unsigned* input, unsigned* output, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    using Channels = asc::std::bitset<8>;
    const Channels requested(input[2 * row]);
    const Channels available(input[2 * row + 1]);
    Channels selected = requested & available;
    output[row] = static_cast<unsigned>(selected.to_ullong());
}
```

## 关联API

- [`asc::std::bitset`](bitset.md)
- [本头文件的接口列表](asc_std_bitset.md)
