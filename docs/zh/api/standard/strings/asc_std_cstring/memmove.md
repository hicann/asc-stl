# asc::std::memmove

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

头文件路径为：`<asc/std/cstring>`。

`asc::std::memmove`在允许重叠的内存区之间复制指定字节数。

标准语义参考：[cppreference `cstring`](https://en.cppreference.com/w/cpp/header/cstring)。

## 函数原型

```cpp
namespace asc::std {
void* memmove(void* destination, const void* source, size_t count) noexcept;
}
```

## 参数说明

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `destination` | 输出 | 可写的 void* 首地址，从此处开始至少容纳 count 个字节。 |
| `source` | 输入 | 可读的 const void* 首地址，从此处开始至少有 count 个字节可读。 |
| `count` | 输入 | 操作的字节数；不随源对象或目标对象的类型大小自动换算。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `void *` | 返回目标缓冲区的起始指针。 |

## 约束说明

- 计数非零时，开启库断言会检查指针非空。计数为零时不访问元素。调用方须保证实际访问范围有效。
- 在Host侧和AI Core SIMT编程中使用普通指针。
- AI Core SIMD编程中使用local或generic地址空间的普通指针。
- 允许源与目标范围重叠，两个范围均须容纳count字节。

## 调用示例

### SIMT 编程：在槽位内插入或移除前缀

使用一维网格覆盖 `count` 条记录，每个有效线程处理一条。每条记录占五字节，载荷为四字节。带 `0xAA` 前缀时把载荷左移；无前缀时记录末尾为预留位，把载荷右移再写前缀。两个 `memmove` 的源与目标均在同一槽位中，重叠三个字节。输入、输出整体独立。`[170,1,2,3,4]` 得到 `[1,2,3,4,0]`，`[5,6,7,8,0]` 得到 `[170,5,6,7,8]`。

```cpp
#include <asc/std/cstring>

__global__ void toggle_packet_prefix(const unsigned char* packets, unsigned char* normalized, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const auto input = packets + 5 * i;
    auto slot = normalized + 5 * i;
    asc::std::memcpy(slot, input, 5);
    if (slot[0] == 0xaa) {
        asc::std::memmove(slot, slot + 1, 4);
        slot[4] = 0;
    } else {
        asc::std::memmove(slot + 1, slot, 4);
        slot[0] = 0xaa;
    }
}
```

## 关联API

- [本头文件的接口列表](asc_std_cstring.md)
