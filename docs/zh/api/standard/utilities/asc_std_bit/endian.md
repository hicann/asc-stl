# asc::std::endian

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

`asc::std::endian`列出大端、小端与本机字节序标签。

标准语义参考：[cppreference `bit`](https://en.cppreference.com/w/cpp/header/bit)。

## 声明

```cpp
namespace asc::std {
enum class endian;
} // namespace asc::std
```


| 枚举成员 | 含义 |
| --- | --- |
| `little` | 低位字节位于较低地址。 |
| `big` | 高位字节位于较低地址。 |
| `native` | 当前编译目标的顺序。 |

## 约束说明

- `endian::native`与`endian::little`或`endian::big`之一相等，不支持混合字节序。
- 编译时确定 native 的值。950PR Kernel 使用小端；可移植代码可通过比较枚举成员判断目标的字节顺序。

## 调用示例

### SIMT 编程：读取大端格式的采样值

输入缓冲区按 16 位对齐，已将文件中的大端字节原样复制到 `unsigned short` 元素中。一个线程解码一个样本。小端设备交换两字节，大端设备直接使用原值。字节序列 `[0x12, 0x34, 0x00, 0xff]` 表示两个样本，解码后数值为 `[4660, 255]`。

按一维网格启动至少 `count` 个线程。输入、输出使用独立缓冲区，超出任务数的线程直接返回。

```cpp
#include <asc/std/bit>
#include <asc/std/cstddef>

__global__ void decode_big_endian_samples(const unsigned short* words, unsigned short* samples, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const unsigned short stored = words[i];
    if constexpr (asc::std::endian::native == asc::std::endian::little) {
        samples[i] = asc::std::byteswap(stored);
    } else {
        samples[i] = stored;
    }
}
```

## 关联API

- [本头文件的接口列表](asc_std_bit.md)
