# asc::std::fill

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

头文件路径为：`<asc/std/algorithm>`。

`asc::std::fill`把范围内每个元素赋为给定值；在调用者所在执行主体内顺序执行。

标准语义参考：[cppreference `algorithm`](https://en.cppreference.com/w/cpp/header/algorithm)。

## 函数原型

### 原型1

```cpp
namespace asc::std {
template <class ForwardIterator, class T>
constexpr void fill(ForwardIterator first, ForwardIterator last, const T& value);
}  // namespace asc::std
```

该原型适用于`C++17+`，可用位置为Host、AI Core SIMD编程、AI Core SIMT编程。

## 参数说明

### 原型1的参数

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `ForwardIterator` | 遍历输入范围所使用的迭代器类型；须满足原型要求的遍历能力。 |
| `T` | 待填充值的类型，须可赋给范围内元素。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `first` | 输入 | 待填充范围的起始迭代器或指针。 |
| `last` | 输入 | 待填充范围的结束位置，不包含该位置。 |
| `value` | 输入 | 待填充的值，按顺序赋给[first, last)内每个元素。 |

## 返回值说明

无返回值。

## 约束说明

- 使用C++17。
- 提供顺序执行且不进行动态内存分配的重载。

## 调用示例

### SIMT · 展开分块零点

每行输入一个初始化值，将其填入该行四个槽。一维网格每线程处理一行。输入行 `3, 9` 的结果为 `[3, 3, 3, 3], [9, 9, 9, 9]`。

```cpp
#include <asc/std/algorithm>
#include <asc/std/cstddef>

__global__ void init_fill(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int* row = input + 1 * i;
    int* dest = output + 4 * i;
    asc::std::fill(dest, dest + 4, row[0]);
}
```

## 关联API

- [`asc::parallel::fill`](../../../extension/device_parallel_algorithms_and_arguments/asc_algorithm/parallel_fill.md)：使用执行策略提交异步设备操作。
