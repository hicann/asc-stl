# asc::std::size_t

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

头文件为 `<asc/std/cstring>`。

`asc::std::size_t` 是 sizeof 表达式的无符号整数类型。memcpy、memmove 和 memset 的长度参数以字节为单位；strlen 返回终止符之前的字符数。

## 声明

```cpp
namespace asc::std {
using size_t = decltype(sizeof(0));
}
```

## 约束说明

从更宽的类型或带符号值转换前，应检查值能否用 size_t 表示。底层整数类型由目标平台决定。

## 调用示例

以一个 AI Core 执行，out 指向可写 3 个 int 的全局内存。三个 char 分别为 a、b 和终止符。size_t 保存总字节数和字符串长度，将后者用于 memcpy 时只复制前两个字符，目标末尾的 ? 保持不变。预期写入 `[3, 2, 1]`。

```cpp
#include <asc/std/cstring>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_cstring_size_t(__gm__ int* out)
{
    const char src[] = {'a', 'b', '\0'};
    char dst[] = {'?', '?', '?'};
    const s::size_t bytes = sizeof(src);
    const s::size_t length = s::strlen(src);
    s::memcpy(dst, src, length);
    out[0] = static_cast<int>(bytes);
    out[1] = static_cast<int>(length);
    out[2] = dst[0] == 'a' && dst[1] == 'b' && dst[2] == '?';
}
```

## 关联API

- [本头文件的接口列表](asc_std_cstring.md)
