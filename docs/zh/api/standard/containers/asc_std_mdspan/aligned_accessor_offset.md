# asc::std::aligned_accessor::offset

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

头文件路径为：`<asc/std/mdspan>`。

`asc::std::aligned_accessor::offset`按映射结果移动底层数据句柄。

标准语义参考：[cppreference `mdspan`](https://en.cppreference.com/w/cpp/header/mdspan)。

## 函数原型

所属类型：[`asc::std::aligned_accessor`](aligned_accessor.md)。

```cpp
// asc::std::aligned_accessor 类内的声明节选；模板形参和其他成员由所属类提供。
constexpr typename offset_policy::data_handle_type offset(data_handle_type pointer, size_t index) const noexcept;
```

## 参数说明

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `pointer` | 输入 | 被前移的元素数据句柄；须满足访问器的对齐要求。 |
| `index` | 输入 | 前移的元素个数，非负值；结果为pointer + index。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `typename offset_policy::data_handle_type` | 返回给定多维索引映射到的底层存储偏移。 |

## 约束说明

- 开启 Host 库断言时，非零偏移要求指针非空。偏移结果须位于同一数组或其尾后位置。
- Host、AI Core SIMD编程 和AI Core SIMT编程兼容plain pointer域。

## 调用示例

每个线程处理一个分块。输入的每行有 4 个 int 特征，提取第 3 个通道写入稀疏特征流。输入首地址按 16 字节对齐，每行跨度也为 16 字节。偏移到第二个元素后用偏移策略继续寻址。 输入 [10,20,30,40], [50,60,70,80] 时输出 [30, 70]。

```cpp
#include <asc/std/mdspan>
#include <asc/std/cstddef>

__global__ void tensor_aligned_accessor_offset(const int* input, int* output, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    using Features = asc::std::aligned_accessor<const int, 16>;
    Features access;
    const int* first = input + 4 * row;
    auto tail = access.offset(first, 1);
    Features::offset_policy shifted;
    output[row] = shifted.access(tail, 1);
}
```

## 关联API

- [`asc::std::aligned_accessor`](aligned_accessor.md)
- [本头文件的接口列表](asc_std_mdspan.md)
