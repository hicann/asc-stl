# asc::std::unwrap_ref_decay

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

头文件路径为：`<asc/std/functional>`。

`asc::std::unwrap_ref_decay`计算引用包装器解包与类型退化后的结果类型。

标准语义参考：[cppreference `functional`](https://en.cppreference.com/w/cpp/header/functional)。

## 声明

```cpp
namespace asc::std {
template<class T> struct unwrap_ref_decay;
} // namespace asc::std
```

## 约束说明

- 支持标准可调用对象和成员指针形式。

## 调用示例

### SIMT 编程：借用局部校准状态

包装器引用当前线程的局部数据，使用期间原对象一直有效。

```cpp
#include <asc/std/functional>

namespace functional_unwrap_ref_decay {
CANN_ASC_STL_API int apply(int x, int y)
{
    auto state = asc::std::ref(x);
    using Access = typename asc::std::unwrap_ref_decay<const asc::std::reference_wrapper<int>&>::type;
    Access accumulator = state.get();
    accumulator += y;
    return x;
}
}

__global__ void apply_unwrap_ref_decay(const int* input, const int* parameter, int* output, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i < count) {
        output[i] = functional_unwrap_ref_decay::apply(input[i], parameter[i]);
    }
}
```

## 关联API

- [本头文件的接口列表](asc_std_functional.md)
