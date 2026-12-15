# asc::sub_block_index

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

头文件为 `<asc/hierarchy>`。

`asc::sub_block_index`返回当前执行单元的Sub Block索引。

## 函数原型

```cpp
namespace asc {
unsigned int sub_block_index() noexcept;
} // namespace asc
```

## 参数说明

无参数。

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `unsigned int` | 当前子块在所属 AI Core 内的编号，从 0 开始。 |

## 约束说明

在 SIMD 核函数中调用。

## 调用示例

```cpp
#include <asc/hierarchy>

__global__ __vector__ void example(__gm__ unsigned int* output)
{
    const auto block = asc::block_index();
    const auto sub_blocks = asc::sub_block_count();
    const auto sub_block = asc::sub_block_index();
    output[block * sub_blocks + sub_block] = asc::sub_block_index();
}
```

**预期结果**　子块编号从 0 开始。若该块只有 1 个子块，则写入 0。

## 关联API

- [本头文件的接口列表](asc_hierarchy.md)
