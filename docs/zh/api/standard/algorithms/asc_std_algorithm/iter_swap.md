# asc::std::iter_swap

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

头文件路径为：`<asc/std/algorithm>`、`<asc/std/iterator>`。

`asc::std::iter_swap`交换两个迭代器所指向的元素；在调用者所在执行主体内顺序执行。

标准语义参考：[cppreference `algorithm`](https://en.cppreference.com/w/cpp/header/algorithm)。

## 函数原型

```cpp
namespace asc::std {
template <class ForwardIterator1, class ForwardIterator2>
constexpr auto iter_swap(ForwardIterator1 left, ForwardIterator2 right) noexcept(
    noexcept(swap(*left, *right))) -> decltype(void(swap(*left, *right)));
}  // namespace asc::std
```

此原型对应头文件：`<asc/std/algorithm>`、`<asc/std/iterator>`。

## 参数说明

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `ForwardIterator1` | 遍历输入范围所使用的迭代器类型；须满足原型要求的遍历能力。 |
| `ForwardIterator2` | 遍历输入范围所使用的迭代器类型；须满足原型要求的遍历能力。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `a` | 输入 | 指向本次操作位置的迭代器；所指范围须在调用期间有效。 |
| `b` | 输入 | 指向本次操作位置的迭代器；所指范围须在调用期间有效。 |

## 返回值说明

无返回值。

## 约束说明

- 对 `common_iterator` 的专用重载要求两端均持有可解引用的迭代器。开启库断言时会拒绝哨兵状态。
- 提供顺序执行且不进行动态内存分配的重载。
- 支持非I/O范围、数组和用户容器。

## 调用示例

### SIMT · 交换首尾通道

用迭代器交换两个指定位置，其余通道保持原序。一维网格每线程处理一行。输入行 `[9, 2, 6, 1], [0, 3, 0, 4]` 的结果为 `[1, 2, 6, 9], [4, 3, 0, 0]`。

```cpp
#include <asc/std/algorithm>
#include <asc/std/cstddef>

__global__ void stage_iter_swap(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int* row = input + 4 * i;
    int values[4];
    asc::std::copy_n(row, 4, values);
    asc::std::iter_swap(values, values + 3);
    asc::std::copy_n(values, 4, output + 4 * i);
}
```

## 关联API

- [本头文件的接口列表](asc_std_algorithm.md)
