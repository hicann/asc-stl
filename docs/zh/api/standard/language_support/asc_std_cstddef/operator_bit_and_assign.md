# asc::std::operator&=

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

仅保留两个操作数都为 1 的位，结果写回左操作数。

标准语义参考：[cppreference `cstddef`](https://en.cppreference.com/w/cpp/header/cstddef)。

## 函数原型

```cpp
namespace asc::std {
constexpr byte& operator&=(byte& lhs, byte rhs) noexcept;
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

### SIMT 编程：清除每行末字节的填充位

每行只有 5 个有效像素，打包后占一个字节，有效像素放在低 5 位。每个线程处理一行，用 `&=` 清除局部字节中的三个填充位，再写入输出。输入 `[0xff, 0x2a, 0x00]`，输出 `[0x1f, 0x0a, 0x00]`。

按一维网格启动至少 `count` 个线程。输入有 `count` 个元素，输出有 `count` 个元素，两者使用独立缓冲区。

```cpp
#include <asc/std/cstddef>

__global__ void trim_mask_tail(const unsigned char* input, unsigned char* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    asc::std::byte row{input[i]};
    row &= asc::std::byte{0x1f};
    output[i] = asc::std::to_integer<unsigned char>(row);
}
```

## 关联API

- [本头文件的接口列表](asc_std_cstddef.md)
