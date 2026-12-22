# asc::std::mbrtowc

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

`asc::std::mbrtowc`将下一个多字节字符解码为宽字符。

该接口的可用位置为Host（完整接口）、Device（C locale相关接口）。

标准语义参考：[cppreference `cwchar`](https://en.cppreference.com/w/cpp/header/cwchar)。

## 函数原型

```cpp
namespace asc::std {
size_t mbrtowc(wchar_t* output, const char* input, size_t count, mbstate_t* state) noexcept;
} // namespace asc::std
```

## 参数说明

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `output` | 输出 | 指向接收解码结果的可写宽字符。传入空指针时仍执行转换，但不保存字符。 |
| `input` | 输入 | 待解码的多字节序列起点，最多读取长度参数指定的字节数；不要求缓冲区以零终止。空指针按相应函数的空字符串调用规则处理。 |
| `count` | 输入 | 最多可读取的输入字节数；输出对象须在写入时有效。 |
| `state` | 输入/输出 | Host 使用 `mbstate_t` 保存转换状态，传入空指针时使用内部状态。Device 忽略此参数，不读取或修改状态对象。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `size_t` | 返回已完成字符消耗的输入字节数并按需要写入output；空字符返回0，编码错误返回size_t(-1)，输入不足返回size_t(-2)。 |

## 约束说明

- Host行为遵循系统`<cwchar>`提供的同名接口；字符转换和排序受当前C语言区域设置影响。
- Device固定为无状态单字节转换，仅支持ASCII及空字符；超出范围时按本接口返回值说明报告失败。
- Host 上并行转换不同字符序列时，每个序列应使用独立的状态对象。

## 调用示例

### SIMT · 将字节输入展开为宽字符

每项一个字节。先把目的码元置为问号，设备遇到非法字节时保持替代值。 一维网格每线程处理一条。`[65,0,128]` 对应 `[65,0,63]`。

```cpp
#include <asc/std/cwchar>
#include <asc/std/cstddef>

__global__ void decode_token_unit(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const char byte = static_cast<char>(input[i]);
    wchar_t unit = L'?';
    asc::std::mbrtowc(&unit, &byte, 1, nullptr);
    output[i] = static_cast<int>(unit);
}
```

## 关联API

- [本头文件的接口列表](asc_std_cwchar.md)
