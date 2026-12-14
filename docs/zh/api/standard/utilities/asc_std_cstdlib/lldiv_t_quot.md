# asc::std::lldiv_t::quot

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

头文件路径为：`<asc/std/cstdlib>`。

`asc::std::lldiv_t::quot`保存整数除法结果的商。

标准语义参考：[cppreference `cstdlib`](https://en.cppreference.com/w/cpp/header/cstdlib)。

## 声明

所属类型：[`asc::std::lldiv_t`](lldiv_t.md)。

```cpp
long long quot;
```

## 约束说明

成员按名称访问。quot 是向零取整的商。

## 调用示例

### SIMT · 计算全局嵌入行的分片号

行号起点为 `2^32`，每个分片存 128 行。示例只写出选择分片需要的商。一维网格每线程处理一项。对输入 `[0, 127, 128, 321]`，连续输出 `[33554432, 33554432, 33554433, 33554434]`。

```cpp
#include <asc/std/cstdlib>
#include <asc/std/cstddef>

__global__ void embedding_shard(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const long long position = (1LL << 32) + input[i];
    const asc::std::lldiv_t location = asc::std::lldiv(position, 128LL);
    output[i] = static_cast<int>(location.quot);
}
```

## 关联API

- [`asc::std::lldiv_t`](lldiv_t.md)
- [本头文件的接口列表](asc_std_cstdlib.md)
