# asc::std::bit_ceil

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

`asc::std::bit_ceil`返回不小于输入的最小2的幂。

标准语义参考：[cppreference `bit`](https://en.cppreference.com/w/cpp/header/bit)。

## 函数原型

```cpp
namespace asc::std {
template<class T> [[nodiscard]] constexpr T bit_ceil(T value) noexcept;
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
| `value` | 输入 | 待向上取整到2的幂的无符号整数；返回不小于它的最小2的幂。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `T` | 返回不小于输入的最小2的幂。 |

## 约束说明

可传入 `unsigned char`、`unsigned short`、`unsigned int`、`unsigned long` 或 `unsigned long long`。编译目标启用 128 位整数扩展时也接受 `__uint128_t`。 结果必须能以输入类型表示；例如 8 位 unsigned char 的最大合法输入为 128。

## 调用示例

### SIMT 编程：确定每行归约所需的叶子数

归约树为每行分配数量为 2 的幂的叶子，空行也保留一个中性元素的位置。一个线程读取一个 8 位行长，返回能容纳其全部元素的最小树宽。输出也是 8 位，行长超过 128 时以 0 标记超出容量并跳过 `bit_ceil`。输入 `[0, 8, 9, 127, 128, 129]`，得到 `[1, 8, 16, 128, 128, 0]`。

按一维网格启动至少 `count` 个线程。输入、输出使用独立缓冲区，超出任务数的线程直接返回。

```cpp
#include <asc/std/bit>
#include <asc/std/cstddef>

__global__ void reduction_widths(const unsigned char* lengths, unsigned char* widths, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const unsigned char length = lengths[i];
    widths[i] = length <= 128 ? asc::std::bit_ceil(length) : 0;
}
```

## 关联API

- [本头文件的接口列表](asc_std_bit.md)
