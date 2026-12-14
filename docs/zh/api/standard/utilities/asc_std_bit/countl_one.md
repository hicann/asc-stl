# asc::std::countl_one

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

`asc::std::countl_one`统计从最高位起连续的一位数。

标准语义参考：[cppreference `bit`](https://en.cppreference.com/w/cpp/header/bit)。

## 函数原型

```cpp
namespace asc::std {
template<class T> constexpr int countl_one(T value) noexcept;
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
| `value` | 输入 | 待统计的无符号整数值；统计从最高位起连续为1的位数。 |

## 返回值说明

| 返回类型 | 含义 |
| --- | --- |
| `int` | 从最高位起连续的 1 的个数；各位都是 1 时等于 T 的位宽。 |

## 约束说明

可传入 `unsigned char`、`unsigned short`、`unsigned int`、`unsigned long` 或 `unsigned long long`。编译目标启用 128 位整数扩展时也接受 `__uint128_t`。

## 调用示例

### SIMT 编程：读取从高位开始的有效像素段

一行含 8 个像素，位 7 对应最左像素，1 表示有效。每个线程读取一行的掩码，输出从左端起连续有效的像素数。输入 `[0xff, 0xf2, 0x7f]`，得到 `[8, 4, 0]`；中间出现 0 后，其后的置位不会计入。

按一维网格启动至少 `count` 个线程。输入、输出使用独立缓冲区，超出任务数的线程直接返回。

```cpp
#include <asc/std/bit>
#include <asc/std/cstddef>

__global__ void valid_prefix_length(const unsigned char* row_masks, int* prefix, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    prefix[i] = asc::std::countl_one(row_masks[i]);
}
```

## 关联API

- [本头文件的接口列表](asc_std_bit.md)
