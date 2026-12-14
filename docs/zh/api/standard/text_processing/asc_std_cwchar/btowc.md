# asc::std::btowc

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

`asc::std::btowc`在单字节字符与宽字符表示之间转换。

该接口的可用位置为Host（完整接口）、Device（C locale相关接口）。

标准语义参考：[cppreference `cwchar`](https://en.cppreference.com/w/cpp/header/cwchar)。

## 函数原型

```cpp
namespace asc::std {
wint_t btowc(int value) noexcept;
} // namespace asc::std
```

## 参数说明

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入 | 待转换为宽字符的单字节字符值；须可表示为unsigned char或等于EOF，等于EOF时返回WEOF。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `wint_t` | 返回对应的宽字符；无法转换时返回`WEOF`。 |

## 约束说明

- Host行为遵循系统`<cwchar>`提供的同名接口；字符转换和排序受当前C语言区域设置影响。
- Device固定为无状态单字节转换，仅支持ASCII及空字符；超出范围时按本接口返回值说明报告失败。
- 不同字符序列使用独立状态对象；字符串输出缓冲区须具有足够容量。

## 调用示例

### SIMT · 将单字节标签解码为宽字符

输入取自原始无符号字节或 -1 流结束标记。设备中无法转换的值和流结束均输出 -1。 一维网格每线程处理一条。`[-1,0,65,128]` 对应 `[-1,0,65,-1]`。

```cpp
#include <asc/std/cwchar>
#include <asc/std/cstddef>

__global__ void decode_field_byte(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const auto unit = asc::std::btowc(input[i]);
    output[i] = unit == WEOF ? -1 : static_cast<int>(unit);
}
```

## 关联API

- [本头文件的接口列表](asc_std_cwchar.md)
