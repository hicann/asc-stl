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

- 计数非零时，开启库断言会检查指针非空。计数为零时不访问元素。调用方须保证实际访问范围有效。
- 在Host侧和AI Core SIMT编程中使用普通指针。
- AI Core SIMD编程中使用local或generic地址空间的普通指针。
- value 指向至少 count 个可读字节。只读输入返回 const void*；可写输入返回 void*。成功时得到原缓冲区内的地址，缓冲区需保持有效。count 为零时不匹配任何字节。

## 调用示例

### SIMT 编程：识别帧标记并规范化载荷

使用一维网格覆盖 `count` 条记录，每个有效线程处理一条。输入记录长 8 字节，`0xFF` 表示载荷起点。只读重载搜索所有 8 字节，包括零字节。最多复制标记之后的 4 字节到独立输出，再用可写重载找到第一个回车并将其及后续位置清零。缺标记时输出 4 个零。输入 `[7,0,255,5,13,13,9,3]` 得到 `[5,0,0,0]`。

```cpp
#include <asc/std/cstring>

__global__ void canonicalize_packets(const unsigned char* packets, unsigned char* payloads, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const auto packet = packets + 8 * i;
    auto payload = payloads + 4 * i;
    asc::std::memset(payload, 0, 4);
    const auto marker = static_cast<const unsigned char*>(asc::std::memchr(packet, 0xff, 8));
    if (marker == nullptr) {
        return;
    }
    const auto available = static_cast<asc::std::size_t>((packet + 8) - (marker + 1));
    const auto copied = available < 4 ? available : 4;
    asc::std::memcpy(payload, marker + 1, copied);
    auto end = static_cast<unsigned char*>(asc::std::memchr(payload, 0x0d, copied));
    if (end != nullptr) {
        asc::std::memset(end, 0, static_cast<asc::std::size_t>(payload + 4 - end));
    }
}
```

## 关联API

- [本头文件的接口列表](asc_std_cstring.md)
