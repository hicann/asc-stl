# asc::std::fill_n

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

`asc::std::fill_n`从起始位置起把指定数量的元素赋为给定值；在调用者所在执行主体内顺序执行。

标准语义参考：[cppreference `algorithm`](https://en.cppreference.com/w/cpp/header/algorithm)。

## 函数原型

### 原型1

```cpp
namespace asc::std {
template <class OutputIterator, class Size, class T>
constexpr OutputIterator fill_n(OutputIterator first, Size count, const T& value);
}  // namespace asc::std
```

该原型适用于`C++17+`，可用位置为Host、AI Core SIMD编程、AI Core SIMT编程。

## 参数说明

### 原型1的参数

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `OutputIterator` | 写入结果范围的迭代器类型；目标存储须有足够容量。 |
| `Size` | 表示待填充元素个数的类型，通常为整型或迭代器差值类型。 |
| `T` | 待填充值的类型，须可赋给目标元素。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `first` | 输入 | 目标输出范围的起始迭代器或指针，从该位置起写入结果。 |
| `count` | 输入 | 从first起待填充的元素个数。 |
| `value` | 输入 | 待填充的值，赋给从first起的count个元素。 |

## 返回值说明

| 适用原型 | 返回值类型 | 含义 |
| --- | --- | --- |
| 原型1 | `OutputIterator` | 返回输出范围中最后一个写入元素之后的位置。 |

## 约束说明

- 使用C++17。
- 提供顺序执行且不进行动态内存分配的重载。

## 调用示例

### SIMT · 初始化四槽输出窗口

每行输入一个初始化值，将其填入该行四个槽。一维网格每线程处理一行。输入行 `3, 9` 的结果为 `[3, 3, 3, 3], [9, 9, 9, 9]`。

```cpp
#include <asc/std/algorithm>
#include <asc/std/cstddef>

__global__ void init_fill_n(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int* row = input + 1 * i;
    int* dest = output + 4 * i;
    asc::std::fill_n(dest, 4, row[0]);
}
```

## 关联API

- [`asc::parallel::fill_n`](../../../extension/device_parallel_algorithms_and_arguments/asc_algorithm/parallel_fill_n.md)：使用执行策略提交异步设备操作。
