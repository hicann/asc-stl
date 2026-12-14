# asc::std::popcount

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

头文件路径为：`<asc/std/bit>`。

`asc::std::popcount`统计置位的二进制位数。

标准语义参考：[cppreference `bit`](https://en.cppreference.com/w/cpp/header/bit)。

## 函数原型

```cpp
namespace asc::std {
template<class T> [[nodiscard]] constexpr int popcount(T value) noexcept;
} // namespace asc::std
```

## 参数说明

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `T` | 无符号整数类型。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入 | 待统计的无符号整数值；统计其二进制表示中为1的位数。 |

## 返回值说明

| 返回类型 | 含义 |
| --- | --- |
| `int` | 输入的二进制表示中值为 1 的位数。 |

## 约束说明

可传入 `unsigned char`、`unsigned short`、`unsigned int`、`unsigned long` 或 `unsigned long long`。编译目标启用 128 位整数扩展时也接受 `__uint128_t`。

## 调用示例

### SIMT 编程：计算二值描述子的汉明距离

两个描述子各占一个 32 位无符号整数，每个线程读取相邻的一对。异或后，共同置位或共同清零的位置变为 0，`popcount` 得到不同位的数量。输入两对 `(0xa5, 0xa1)`、`(0x00, 0xff)`，距离分别为 1、8。输入有 `2 × count` 个字。

按一维网格启动至少 `count` 个线程。输入、输出使用独立缓冲区，超出任务数的线程直接返回。

```cpp
#include <asc/std/bit>
#include <asc/std/cstddef>

__global__ void hamming_distance(const unsigned* descriptors, int* distances, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const unsigned changed = descriptors[2 * i] ^ descriptors[2 * i + 1];
    distances[i] = asc::std::popcount(changed);
}
```

## 关联API

- [本头文件的接口列表](asc_std_bit.md)

[完整使用示例](../../../../../../examples/standard/bit_flags/README.md)。
