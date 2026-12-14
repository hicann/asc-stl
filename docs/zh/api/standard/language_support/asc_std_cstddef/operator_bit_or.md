# asc::std::operator|（byte重载）（函数）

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

头文件路径为：`<asc/std/cstddef>`。

保留任一操作数中为 1 的位，返回新的 asc::std::byte。

标准语义参考：[cppreference `cstddef`](https://en.cppreference.com/w/cpp/header/cstddef)。

## 函数原型

```cpp
namespace asc::std {
constexpr byte operator|(byte lhs, byte rhs) noexcept;
} // namespace asc::std
```

## 参数说明

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `lhs` | 输入 | 左操作数，类型为 `byte`。 |
| `rhs` | 输入 | 右操作数，类型为 `byte`。 |

## 返回值说明

| 返回类型 | 含义 |
| --- | --- |
| `byte` | 保留任一操作数中为 1 的位。 |

## 约束说明

操作数使用 asc::std::byte；要按整数读取结果，可使用 to_integer。

## 调用示例

### SIMT 编程：合并两路激活掩码

两条分支各生成一份按位打包的激活掩码。输入按对交错，每两个字节对应同一组 8 个通道。每个线程取两路的并集，任一路已激活的通道都进入输出。输入 `[0x05, 0x0c, 0x80, 0x01]`，输出 `[0x0d, 0x81]`。

按一维网格启动至少 `count` 个线程。输入有 `2 × count` 个元素，输出有 `count` 个元素，两者使用独立缓冲区。

```cpp
#include <asc/std/cstddef>

__global__ void merge_activation_masks(const unsigned char* input, unsigned char* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const asc::std::byte first{input[2 * i]};
    const asc::std::byte second{input[2 * i + 1]};
    output[i] = asc::std::to_integer<unsigned char>(first | second);
}
```

## 关联API

- [本头文件的接口列表](asc_std_cstddef.md)
