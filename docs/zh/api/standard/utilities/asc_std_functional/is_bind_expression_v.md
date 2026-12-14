# asc::std::is_bind_expression_v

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

`asc::std::is_bind_expression_v`判断类型是否为`bind`创建的绑定表达式。

标准语义参考：[cppreference `functional`](https://en.cppreference.com/w/cpp/header/functional)。

## 声明

```cpp
namespace asc::std {
template<class T> inline constexpr bool is_bind_expression_v = is_bind_expression<T>::value;
}
```

## 约束说明

- 支持标准可调用对象和成员指针形式。

## 调用示例

### SIMT 编程：预绑定通道校准参数

把当前通道的偏置绑定到加法，实际数据在调用时传入。

```cpp
#include <asc/std/functional>

namespace functional_is_bind_expression_v {
CANN_ASC_STL_API int apply(int x, int y)
{
    auto add_bias = asc::std::bind(asc::std::plus<int>{}, asc::std::placeholders::_1, y);
    static_assert(asc::std::is_bind_expression_v<decltype(add_bias)>);
    return add_bias(x);
}
}

__global__ void apply_is_bind_expression_v(const int* input, const int* parameter, int* output, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i < count) {
        output[i] = functional_is_bind_expression_v::apply(input[i], parameter[i]);
    }
}
```

## 关联API

- [本头文件的接口列表](asc_std_functional.md)
