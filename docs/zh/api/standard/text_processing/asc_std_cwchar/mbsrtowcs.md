# asc::std::mbsrtowcs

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

头文件路径为：`<asc/std/cwchar>`。

`asc::std::mbsrtowcs`将多字节字符串转换为宽字符串。

该接口的可用位置为Host（完整接口）、Device（C locale相关接口）。

标准语义参考：[cppreference `cwchar`](https://en.cppreference.com/w/cpp/header/cwchar)。

## 函数原型

```cpp
namespace asc::std {
size_t mbsrtowcs(wchar_t* destination, const char** source, size_t count, mbstate_t* state) noexcept;
} // namespace asc::std
```

## 参数说明

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `destination` | 输出 | 用于接收结果的目标存储。本调用为同步执行，返回时写入已完成；目标存储在调用期间保持有效即可，且须为待写入内容预留足够空间。 |
| `source` | 输入/输出 | 指向当前输入游标的指针；完成空字符转换时将游标设为空，否则更新为下一未转换位置。destination为空的长度查询不修改游标；源序列在调用期间保持有效。 |
| `count` | 输入 | destination非空时最多写入的wchar_t元素数；为空时计算完整输出长度。 |
| `state` | 输入/输出 | Host 使用 `mbstate_t` 保存转换状态，传入空指针时使用内部状态。Device 忽略此参数，不读取或修改状态对象。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `size_t` | 返回生成的wchar_t元素数，不含终止空字符；编码错误返回size_t(-1)。destination为空时计算所需元素数。 |

## 约束说明

- 源指针及其指向的字符串必须有效。查询所需长度时允许目标指针为空。
- Host行为遵循系统`<cwchar>`提供的同名接口；字符转换和排序受当前C语言区域设置影响。
- Device固定为无状态单字节转换，仅支持ASCII及空字符；超出范围时按本接口返回值说明报告失败。
- Host 上并行转换不同字符序列时，每个序列应使用独立的状态对象。
- Device 上分段转换时，下一次调用从更新后的 `*source` 继续。

## 调用示例

### SIMT · 逐行展开以零结尾的双字节标签

两个字节后追加终止符。输出写入的宽字符数，遇到非法字节时输出 -1。 一维网格每线程处理一条。`[65,66,65,0,65,128]` 对应 `[2,1,-1]`。

```cpp
#include <asc/std/cwchar>
#include <asc/std/cstddef>

__global__ void widen_code_pair(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const char text[] = {static_cast<char>(input[2 * i]), static_cast<char>(input[2 * i + 1]), 0};
    const char* next = text;
    wchar_t label[3]{};
    asc::std::mbstate_t state{};
    const auto used = asc::std::mbsrtowcs(label, &next, 3, &state);
    output[i] = used == static_cast<asc::std::size_t>(-1) ? -1 : static_cast<int>(used);
}
```

## 关联API

- [本头文件的接口列表](asc_std_cwchar.md)
