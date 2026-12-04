# asc::std::memchr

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

`asc::std::memchr`在指定字节范围中查找目标字节。

标准语义参考：[cppreference `cstring`](https://en.cppreference.com/w/cpp/header/cstring)。

## 函数原型

```cpp
namespace asc::std {
[[nodiscard]] const void* memchr(const void* value, int character, size_t count) noexcept;
}
```

```cpp
namespace asc::std {
[[nodiscard]] void* memchr(void* value, int character, size_t count) noexcept;
}
```

## 参数说明

### 原型1的参数

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入 | `const void*`。缓冲区首地址，至少有 `count` 个字节可读。 |
| `character` | 输入 | 待查找的目标字节值；按unsigned char解释后逐字节比较。 |
| `count` | 输入 | 被查找的字节数，即缓冲区长度，单位为字节。 |

### 原型2的参数

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入 | `void*`。缓冲区首地址，至少有 `count` 个字节可读。 |
| `character` | 输入 | 待查找的目标字节值；按unsigned char解释后逐字节比较。 |
| `count` | 输入 | 被查找的字节数，即缓冲区长度，单位为字节。 |

## 返回值说明

| 适用原型 | 返回值类型 | 含义 |
| --- | --- | --- |
| 原型1 | `const void *` | 返回匹配位置的指针；没有匹配项时返回空指针。 |
| 原型2 | `void *` | 返回匹配位置的指针；没有匹配项时返回空指针。 |

## 约束说明

- 在Host侧和AI Core SIMT编程中使用普通指针。
- AI Core SIMD编程中使用local或generic地址空间的普通指针。
- value 指向至少 count 个可读字节。只读输入返回 const void*；可写输入返回 void*。成功时得到原缓冲区内的地址，缓冲区需保持有效。count 为零时不匹配任何字节。

## 调用示例

`out` 指向能容纳 4 个 `int` 的全局内存。搜索的长度按字节计，零字节也能匹配。只读输入返回 const void*，可写输入返回 void*。最后一个字节是 0xff，缩短搜索范围或将长度设为零时找不到它或任何字节。预期写入 `[1, 1, 1, 1]`。

```cpp
#include <asc/std/cstring>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_cstring_memchr(__gm__ int* out)
{
    unsigned char bytes[] = {0, 0x80, 0, 0xff};
    const void* input = bytes;
    const void* first = s::memchr(input, 0, 4);
    void* high = s::memchr(bytes, 0xff, 4);
    out[0] = first == bytes;
    out[1] = high == bytes + 3;
    out[2] = s::memchr(input, 0xff, 3) == nullptr;
    out[3] = s::memchr(input, 0, 0) == nullptr;
}
```

## 关联API

- [本头文件的接口列表](asc_std_cstring.md)
