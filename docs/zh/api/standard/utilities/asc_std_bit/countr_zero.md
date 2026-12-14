# asc::std::countr_zero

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

`asc::std::countr_zero`统计从最低位起连续的零位数。

标准语义参考：[cppreference `bit`](https://en.cppreference.com/w/cpp/header/bit)。

## 函数原型

```cpp
namespace asc::std {
template<class T> [[nodiscard]] constexpr int countr_zero(T value) noexcept;
}
```

## 参数说明

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `T` | 输入的无符号整数类型。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入 | 被查询的无符号整数；为0时返回T的二进制位数。 |

## 返回值说明

| 返回类型 | 含义 |
| --- | --- |
| `int` | 从最低位起连续零位的数量；输入为 0 时等于 T 的有效位数。 |

## 约束说明

可传入 `unsigned char`、`unsigned short`、`unsigned int`、`unsigned long` 或 `unsigned long long`。编译目标启用 128 位整数扩展时也接受 `__uint128_t`。 把结果用作位下标前，先排除输入 0。

## 调用示例

### SIMT 编程：定位稀疏行的首个非零列

每行有 32 个列位置，位 0 对应列 0，置位表示非零。每个线程读取一行的占用掩码，通过末尾零位数得到首个非零列的下标。空行写 −1，避免将位宽 32 用作列下标。输入 `[0x00, 0x28, 0x01]`，输出 `[-1, 3, 0]`。

按一维网格启动至少 `count` 个线程。输入、输出使用独立缓冲区，超出任务数的线程直接返回。

```cpp
#include <asc/std/bit>
#include <asc/std/cstddef>

__global__ void first_sparse_column(const unsigned* occupied, int* columns, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const unsigned mask = occupied[i];
    columns[i] = mask == 0 ? -1 : asc::std::countr_zero(mask);
}
```

## 关联API

- [本头文件的接口列表](asc_std_bit.md)
