# asc::std::mbrlen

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

`asc::std::mbrlen`计算下一个多字节字符所占的字节数。

该接口的可用位置为Host（完整接口）、Device（C locale相关接口）。

标准语义参考：[cppreference `cwchar`](https://en.cppreference.com/w/cpp/header/cwchar)。

## 函数原型

```cpp
namespace asc::std {
size_t mbrlen(const char* input, size_t count, mbstate_t* state) noexcept;
} // namespace asc::std
```

## 参数说明

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `input` | 输入 | 待解码的多字节序列起点，最多读取长度参数指定的字节数；不要求缓冲区以零终止。空指针按相应函数的空字符串调用规则处理。 |
| `count` | 输入 | 最多可读取的输入字节数；不要求输入以空字符结尾。 |
| `state` | 输入/输出 | Host 使用 `mbstate_t` 保存转换状态，传入空指针时使用内部状态。Device 忽略此参数，不读取或修改状态对象。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `size_t` | 返回已完成字符消耗的输入字节数；空字符返回0，编码错误返回size_t(-1)，输入不足返回size_t(-2)。 |

## 约束说明

- Host行为遵循系统`<cwchar>`提供的同名接口；字符转换和排序受当前C语言区域设置影响。
- Device固定为无状态单字节转换，仅支持ASCII及空字符；超出范围时按本接口返回值说明报告失败。
- Host 上并行转换不同字符序列时，每个序列应使用独立的状态对象。

## 调用示例

### SIMT · 检查定宽字段首字节的可读长度

每行保存字节值和可读长度（0 或 1），输出消费长度，非法和不足分别编码为 -1 和 -2。 一维网格每线程处理一条。`[65,1,0,1,128,1,65,0]` 对应 `[1,0,-1,-2]`。

```cpp
#include <asc/std/cwchar>
#include <asc/std/cstddef>

__global__ void inspect_token_width(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const char first = static_cast<char>(input[2 * i]);
    const unsigned length = static_cast<unsigned>(input[2 * i + 1]);
    const auto used = asc::std::mbrlen(&first, length, nullptr);
    if (used == static_cast<asc::std::size_t>(-1)) {
        output[i] = -1;
    } else if (used == static_cast<asc::std::size_t>(-2)) {
        output[i] = -2;
    } else {
        output[i] = static_cast<int>(used);
    }
}
```

## 关联API

- [本头文件的接口列表](asc_std_cwchar.md)
