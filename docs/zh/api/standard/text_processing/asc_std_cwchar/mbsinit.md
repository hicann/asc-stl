# asc::std::mbsinit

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

`asc::std::mbsinit`在调用方保存的多字节转换状态下处理宽字符或多字节序列。

该接口的可用位置为Host（完整接口）、Device（C locale相关接口）。

标准语义参考：[cppreference `cwchar`](https://en.cppreference.com/w/cpp/header/cwchar)。

## 函数原型

```cpp
namespace asc::std {
int mbsinit(const mbstate_t* state) noexcept;
} // namespace asc::std
```

## 参数说明

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `state` | 输入 | 存储多字节转换进度的mbstate_t对象；仅查询是否为初始状态，空指针也视为初始状态。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `int` | 状态为初始转换状态或state为空时返回非零，否则返回0。 |

## 约束说明

- Host行为遵循系统`<cwchar>`提供的同名接口；字符转换和排序受当前C语言区域设置影响。
- Device固定为无状态单字节转换，仅支持ASCII及空字符；超出范围时按本接口返回值说明报告失败。
- 不同字符序列使用独立状态对象；字符串输出缓冲区须具有足够容量。

## 调用示例

### SIMT · 确认每条转换流到达字符边界

每线程有独立的零初始化状态。转换一字节标签后，只有转换成功且状态回到初态，才将该标签标为可提交。 一维网格每线程处理一条。`[65,0,255]` 对应 `[1,1,0]`。

```cpp
#include <asc/std/cwchar>
#include <asc/std/cstddef>

__global__ void finish_text_stream(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    asc::std::mbstate_t state{};
    const char byte = static_cast<char>(input[i]);
    wchar_t tag{};
    const auto used = asc::std::mbrtowc(&tag, &byte, 1, &state);
    output[i] = used != static_cast<asc::std::size_t>(-1) && asc::std::mbsinit(&state);
}
```

## 关联API

- [本头文件的接口列表](asc_std_cwchar.md)
