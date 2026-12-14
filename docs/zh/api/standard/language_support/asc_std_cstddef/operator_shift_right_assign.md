# `asc::std::operator>>=`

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

将 `lhs` 的各位向右移动 `shift` 位，空出的位置补 0。结果写回 `lhs`。

标准语义参考：[cppreference `cstddef`](https://en.cppreference.com/w/cpp/header/cstddef)。

## 函数原型

```cpp
namespace asc::std {
template<class Integer> constexpr byte& operator>>=(byte& lhs, Integer shift) noexcept;
} // namespace asc::std
```

## 参数说明

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `Integer` | 移位位数的整数类型。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `lhs` | 输入/输出 | 保存结果的可修改 `byte` 对象。 |
| `shift` | 输入 | 右移的位数。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `byte&` | 更新后的 `lhs` 的引用。 |

## 约束说明

位移量必须是整数，且在 [0, unsigned int 的位宽) 范围内。运算先将 byte 转为 unsigned int，再把结果转换回 byte。

## 调用示例

### SIMT 编程：把四个两位标签展开到连续位置

每个线程读取一个打包字节，从最低两位开始解码。每取出一个标签，用 `>>=` 将余下标签移到低位。输出缓冲区容纳 `4 × count` 个字节，每个输入占连续四个输出位置。输入 `0x63` 得到 `[3, 0, 2, 1]`。

按一维网格启动至少 `count` 个线程。输入有 `count` 个元素，输出有 `4 × count` 个元素，两者使用独立缓冲区。

```cpp
#include <asc/std/cstddef>

__global__ void unpack_four_labels(const unsigned char* input, unsigned char* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    asc::std::byte packed{input[i]};
    for (unsigned col = 0; col < 4; ++col) {
        output[4 * i + col] = asc::std::to_integer<unsigned char>(packed & asc::std::byte{3});
        packed >>= 2u;
    }
}
```

## 关联API

- [本头文件的接口列表](asc_std_cstddef.md)
