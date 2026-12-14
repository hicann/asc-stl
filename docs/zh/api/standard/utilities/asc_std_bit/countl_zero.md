# asc::std::countl_zero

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

`asc::std::countl_zero`统计从最高位起连续的零位数。

标准语义参考：[cppreference `bit`](https://en.cppreference.com/w/cpp/header/bit)。

## 函数原型

```cpp
namespace asc::std {
template<class T> constexpr int countl_zero(T value) noexcept;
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
| `int` | 从最高位起连续零位的数量；输入为 0 时等于 T 的有效位数。 |

## 约束说明

可传入 `unsigned char`、`unsigned short`、`unsigned int`、`unsigned long` 或 `unsigned long long`。编译目标启用 128 位整数扩展时也接受 `__uint128_t`。

## 调用示例

### SIMT 编程：测量首个活动采样点前的空白

每行 8 个时间点按从高位到低位的顺序打包，1 表示有活动。每个线程返回该行第一个活动点的序号。全零行返回 8，表示整行没有活动。输入 `[0x00, 0x10, 0x80]`，输出 `[8, 3, 0]`。

按一维网格启动至少 `count` 个线程。输入、输出使用独立缓冲区，超出任务数的线程直接返回。

```cpp
#include <asc/std/bit>
#include <asc/std/cstddef>

__global__ void leading_quiescent_samples(const unsigned char* activity, int* first_active, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    first_active[i] = asc::std::countl_zero(activity[i]);
}
```

## 关联API

- [本头文件的接口列表](asc_std_bit.md)
