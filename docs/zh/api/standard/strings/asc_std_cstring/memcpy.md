# asc::std::memcpy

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

`asc::std::memcpy`在非重叠内存区之间复制指定字节数。

标准语义参考：[cppreference `cstring`](https://en.cppreference.com/w/cpp/header/cstring)。

## 函数原型

```cpp
namespace asc::std {
template<int = 0> void* memcpy(void* destination, const void* source, size_t count) noexcept;
} // namespace asc::std
```

设备侧提供上述函数模板，可直接写 `asc::std::memcpy(dst, src, count)`。在使用 GCC 9 或更早版本的Host 应用中，头文件引入系统的 `::memcpy`，此时使用普通函数调用形式。

## 参数说明

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| 未命名int参数 | 默认0，仅参与模板重载排序，不表示待复制对象类型；调用方通常无需提供。 |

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

- 在Host侧和AI Core SIMT编程中使用普通指针。
- AI Core SIMD编程中使用local或generic地址空间的普通指针。
- 两个范围必须有效且互不重叠。复制按字节数进行，遇到零字节也会继续。两个内存区可能重叠时使用 `memmove`。

## 调用示例

`out` 指向能容纳 5 个 `int` 的全局内存。从 const void* 源向独立的可写缓冲区复制 3 字节，零字节按原样复制，返回目标起点。函数模板也可写成 memcpy<>，此处长度为零，目标最后一个字节保留 4。预期写入 `[1, 6, 0, 9, 4]`。

```cpp
#include <asc/std/cstring>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_cstring_memcpy(__gm__ int* out)
{
    const unsigned char src[] = {6, 0, 9};
    unsigned char dst[] = {1, 2, 3, 4};
    void* result = s::memcpy(dst, src, 3);
    s::memcpy<>(dst + 3, src, 0);
    out[0] = result == dst;
    for (int i = 0; i < 4; ++i) {
        out[i + 1] = dst[i];
    }
}
```

## 关联API

- [本头文件的接口列表](asc_std_cstring.md)
