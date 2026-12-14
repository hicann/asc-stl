# asc::std::operator^=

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

仅在两个操作数相应位不同时置 1，结果写回左操作数。

标准语义参考：[cppreference `cstddef`](https://en.cppreference.com/w/cpp/header/cstddef)。

## 函数原型

```cpp
namespace asc::std {
constexpr byte& operator^=(byte& lhs, byte rhs) noexcept;
} // namespace asc::std
```

## 参数说明

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `lhs` | 输入/输出 | 保存结果的可修改 `byte` 对象。 |
| `rhs` | 输入 | 右操作数，类型为 `byte`。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `byte&` | 更新后的 `lhs` 的引用。 |

## 约束说明

复合赋值要求左操作数是可修改的 byte 左值；返回的 byte& 引用该对象。

## 调用示例

### SIMT 编程：将两次增量更新应用到掩码

每个线程读取连续的三个字节，分别是原始掩码和两次变化掩码。每次用 `^=` 翻转指定的位，某一位连续翻转两次就恢复原值。输入 `[0x30, 0x05, 0x01]` 输出 `0x34`。

按一维网格启动至少 `count` 个线程。输入有 `3 × count` 个元素，输出有 `count` 个元素，两者使用独立缓冲区。

```cpp
#include <asc/std/cstddef>

__global__ void apply_mask_delta(const unsigned char* input, unsigned char* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    asc::std::byte mask{input[3 * i]};
    mask ^= asc::std::byte{input[3 * i + 1]};
    mask ^= asc::std::byte{input[3 * i + 2]};
    output[i] = asc::std::to_integer<unsigned char>(mask);
}
```

## 关联API

- [本头文件的接口列表](asc_std_cstddef.md)
