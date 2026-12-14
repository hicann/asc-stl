# offsetof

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

头文件路径为：`<asc/std/cstddef>`。

`offsetof`计算给定成员相对于标准布局类型对象起始地址的字节偏移。

标准语义参考：[cppreference `cstddef`](https://en.cppreference.com/w/cpp/header/cstddef)。

## 声明

```cpp
#define offsetof(type, member) __builtin_offsetof(type, member)
```

## 约束说明

type 应为标准布局类型，member 为其非静态数据成员且不能是位域。结果为以字节计的 size_t 常量。优先采用系统头提供的宏。

## 调用示例

### SIMT 编程：从定长记录中读取通道编号

输入按 `ChannelRecord` 的布局连续存储，结构包含两个单字节字段。一个线程读一条记录，用 `sizeof` 找到记录起点，用 `offsetof` 找到通道字段。每个字段均按字节访问。输入 `[9, 2, 7, 4]` 表示两条记录，输出通道号 `[2, 4]`。

按一维网格启动至少 `count` 个线程。输入有 `2 × count` 个元素，输出有 `count` 个元素，两者使用独立缓冲区。

```cpp
#include <asc/std/cstddef>

struct ChannelRecord {
    unsigned char tag;
    unsigned char channel;
};

__global__ void extract_channel_id(const unsigned char* input, unsigned char* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const auto base = i * sizeof(ChannelRecord);
    output[i] = input[base + offsetof(ChannelRecord, channel)];
}
```

## 关联API

- [本头文件的接口列表](asc_std_cstddef.md)
