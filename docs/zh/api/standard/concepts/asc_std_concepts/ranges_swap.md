# asc::std::ranges::swap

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

头文件路径为：`<asc/std/concepts>`。

`asc::std::ranges::swap`是交换两个值的定制点对象：优先ADL发现的`swap`，其次等长数组逐元素交换，再次用`exchange`做移动交换。

标准语义参考：[cppreference `concepts`](https://en.cppreference.com/w/cpp/header/concepts)。

## 声明

在 `asc::std::ranges` 命名空间中，`swap` 是一个可调用对象。调用 `swap(left, right)` 会修改两个参数，返回类型为 `void`。

```cpp
namespace asc::std::ranges {
inline constexpr __swap_detail::__fn swap{};
}
```

若类型所在的命名空间提供了适用的 `swap`，则把两个参数转发给它。数组参数须为等长的数组引用，元素也必须能交换。其余情形要求两个可修改的同类型左值，支持移动构造和移动赋值。

## 约束说明

- 优先使用ADL可找到的swap；参数是否可用及异常规格按该自定义调用判断。
- 其次支持等长数组逐元素交换；最后对可移动构造、可从右值赋值的同类型左值使用移动交换。
- 参与的对象须在整个调用期间有效；交换不会延长其生命周期，异常规格取决于被选中的实际操作。

## 调用示例

### SIMT 编程：规范化区间左右端点

一维网格逐项处理两组整数数据。在调用表达式处交换两个线程局部值。

```cpp
#include <asc/std/concepts>

namespace concept_ranges_swap {
template<class T>
CANN_ASC_STL_API T select(T x, T y)
{
    if (x > y) {
        asc::std::ranges::swap(x, y);
    }
    return x;
}
}

__global__ void apply_ranges_swap(const int* left, const int* right,
                          int* result, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i < count) {
        result[i] = concept_ranges_swap::select(left[i], right[i]);
    }
}
```

## 关联API

- [本头文件的接口列表](asc_std_concepts.md)
