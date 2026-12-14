# CHAR_BIT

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

头文件路径为：`<asc/std/climits>`。

`CHAR_BIT` 给出一个 C++ 字节占用的二进制位数。sizeof(char) 始终等于 1，这里一个字节含 8 位。

标准语义参考：[cppreference `climits`](https://en.cppreference.com/w/cpp/header/climits)。

## 声明

直接使用 `CHAR_BIT`，不带括号。在 950PR 上，表达式的类型为 `int`。

## 约束说明

`sizeof` 的单位是字节。将 `sizeof(T)` 乘以 `CHAR_BIT` 可得到位数。

## 调用示例

### SIMT 编程：展开压缩掩码

使用覆盖全部 `count` 个输出的一维网格，每个有效线程写一个结果。将压缩掩码展开为每个位置一个 0 或 1。最低有效位代表该字节的第一个位置。输入 `packed` 至少有向上取整的 `count / CHAR_BIT` 个字节，输出 `active` 有 `count` 项。950PR 的 `CHAR_BIT` 为 8；输入 `[0x85, 0x02]`、`count = 10`，输出 `[1,0,1,0,0,0,0,1,0,1]`。

```cpp
#include <asc/std/climits>
#include <asc/std/cstdint>

__global__ void unpack_mask_bits(const unsigned char* packed, unsigned* active, unsigned count)
{
    const auto i = static_cast<asc::std::uintmax_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const auto byte = packed[i / CHAR_BIT];
    active[i] = (byte >> (i % CHAR_BIT)) & 1u;
}
```

## 关联API

- [本头文件的接口列表](asc_std_climits.md)
