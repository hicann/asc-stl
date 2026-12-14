# asc::std::integer_sequence::size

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

头文件路径为：`<asc/std/utility>`。

`asc::std::integer_sequence::size`返回当前对象包含的元素数量。

标准语义参考：[cppreference `utility`](https://en.cppreference.com/w/cpp/header/utility)。

## 函数原型

所属类型：[`asc::std::integer_sequence`](integer_sequence.md)。

```cpp
// asc::std::integer_sequence 类内的声明节选；模板形参和其他成员由所属类提供。
static constexpr size_t size() noexcept;
```

## 参数说明

无参数。

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `size_t` | 返回当前对象包含的元素数量。 |

## 约束说明

- 提供完整的标准形式。

## 调用示例

### SIMT · 用通道数计算描述符宽度

访问三通道记录的最后一个通道，静态 size() 给出每条记录的元素数。 一维网格每线程处理一条。输入 `[[2,3,5],[1,4,7]]` 得到 `[[5],[7]]`。

```cpp
#include <asc/std/utility>
#include <asc/std/cstddef>

__global__ void tile_utility_integer_sequence_size(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    using Channels = asc::std::integer_sequence<int, 0, 1, 2>;
    constexpr auto width = Channels::size();
    output[i] = input[width * i + width - 1];
}
```

## 关联API

- [`asc::std::integer_sequence`](integer_sequence.md)
- [本头文件的接口列表](asc_std_utility.md)
