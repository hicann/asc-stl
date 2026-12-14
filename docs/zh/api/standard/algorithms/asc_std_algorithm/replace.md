# asc::std::replace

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

`asc::std::replace`把范围中等于旧值的元素替换为新值；在调用者所在执行主体内顺序执行。

标准语义参考：[cppreference `algorithm`](https://en.cppreference.com/w/cpp/header/algorithm)。

## 函数原型

### 原型1

```cpp
namespace asc::std {
template <class ForwardIterator, class T>
constexpr void replace(ForwardIterator first, ForwardIterator last, const T& old_value, const T& new_value);
}  // namespace asc::std
```

该原型适用于`C++17+`，可用位置为Host、AI Core SIMD编程、AI Core SIMT编程。

## 参数说明

### 原型1的参数

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `ForwardIterator` | 遍历输入范围所使用的迭代器类型；须满足原型要求的遍历能力。 |
| `T` | 旧值与新值的类型，旧值须可与范围内元素按`operator==`比较，新值须可赋给元素。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `first` | 输入 | 输入范围的起始迭代器或指针。 |
| `last` | 输入 | 输入范围的结束位置，不包含该位置。 |
| `old_value` | 输入 | 待替换的旧值，与范围内元素按相等语义（`operator==`）比较。 |
| `new_value` | 输入 | 替换后的新值，赋给等于old_value的元素。 |

## 返回值说明

无返回值。

## 约束说明

- 使用C++17。
- 提供顺序执行且不进行动态内存分配的重载。

## 调用示例

### SIMT · 重标定保留类号

将局部标签表中的 0 改为 7。一维网格每线程处理一行。输入行 `[9, 2, 6, 1], [0, 3, 0, 4]` 的结果为 `[9, 2, 6, 1], [7, 3, 7, 4]`。

```cpp
#include <asc/std/algorithm>
#include <asc/std/cstddef>

__global__ void stage_replace(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int* row = input + 4 * i;
    int values[4];
    asc::std::copy_n(row, 4, values);
    asc::std::replace(values, values + 4, 0, 7);
    asc::std::copy_n(values, 4, output + 4 * i);
}
```

## 关联API

- [`asc::parallel::replace`](../../../extension/device_parallel_algorithms_and_arguments/asc_algorithm/parallel_replace.md)：使用执行策略提交异步设备操作。
