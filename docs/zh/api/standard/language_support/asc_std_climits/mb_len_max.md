# MB_LEN_MAX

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

头文件为 `<asc/std/climits>`。

`MB_LEN_MAX` 给出实现支持的所有语言环境中，一个多字节字符最多占用的字节数。它是整型常量，可用于声明固定长度数组。

## 声明

直接使用 `MB_LEN_MAX`，不带括号。在 950PR 上，表达式的类型为 `int`。

## 约束说明

字符串结尾的空字符另占一个字节。

## 调用示例

### SIMT 编程：检查变长字符的存储长度

使用覆盖全部 `count` 个输出的一维网格，每个有效线程写一个结果。文本预处理把上游编码器输出的单个字符写入固定 `MB_LEN_MAX` 字节的槽位。先逐项判断运行时字节长度是否能放入槽位，长度 0 表示没有字符。该掩码只判断容量，编码合法性由上游负责。以 950PR 的 16 字节上限为例，长度 `[0,1,4,16,17]` 得到 `[0,1,1,1,0]`。

```cpp
#include <asc/std/climits>
#include <asc/std/cstdint>

__global__ void mark_storable_symbols(const unsigned* encoded_lengths, unsigned* fits, unsigned count)
{
    const auto i = static_cast<asc::std::uintmax_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const unsigned length = encoded_lengths[i];
    fits[i] = length != 0 && length <= MB_LEN_MAX;
}
```

## 关联API

- [本头文件的接口列表](asc_std_climits.md)
