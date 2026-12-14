# asc::std::ignore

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

头文件路径为：`<asc/std/tuple>`。

`asc::std::ignore`忽略赋给该位置的值。

标准语义参考：[cppreference `tuple`](https://en.cppreference.com/w/cpp/header/tuple)。

## 声明

以下为类定义后的对象声明。具体类型是实现细节，调用方直接将`ignore`用作赋值接收器。

```cpp
namespace asc::std {
inline constexpr __ignore_t ignore{};
}
```

## 约束说明

- ignore仅作为赋值接收器，忽略赋入的值；不承诺替代任意构造占位符或持有被赋值对象。

## 调用示例

### SIMT · 跳过描述符中未消费的字段

将二元组解包，只保留第一项作为输出通道号。 一维网格每线程处理一条。输入 `[[4,28],[7,13]]` 得到 `[[4],[7]]`。

```cpp
#include <asc/std/tuple>
#include <asc/std/cstddef>

__global__ void tile_tuple_ignore(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int* row = input + 2 * i;
    int channel{};
    asc::std::tie(channel, asc::std::ignore) = asc::std::make_tuple(row[0], row[1]);
    output[i] = channel;
}
```

## 关联API

- [本头文件的接口列表](asc_std_tuple.md)
