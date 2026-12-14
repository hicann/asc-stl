# asc::std::placeholders::_1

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

`asc::std::placeholders::_1`表示绑定表达式调用时的第1个实参占位符。

标准语义参考：[cppreference `functional`](https://en.cppreference.com/w/cpp/header/functional)。

## 声明

以下为占位符对象声明；`__ph`是实现类型，调用方直接使用`placeholders::_1`，无需命名其类型。

```cpp
namespace asc::std::placeholders {
inline constexpr __ph<1> _1{};
}
```

## 约束说明

- 支持标准可调用对象和成员指针形式。

## 调用示例

### SIMT 编程：从描述符选取第 1 个字段

每条记录包含十个 int 字段。将占位符绑定到恒等投影，再用记录的十个字段调用。

```cpp
#include <asc/std/functional>

namespace functional_placeholders_1 {
CANN_ASC_STL_API int apply(const int* fields)
{
    auto select = asc::std::bind(asc::std::identity{}, asc::std::placeholders::_1);
    return select(fields[0], fields[1], fields[2], fields[3], fields[4], fields[5], fields[6], fields[7], fields[8], fields[9]);
}
}

__global__ void apply_placeholders_1(const int* fields, int* output, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i < count) {
        output[i] = functional_placeholders_1::apply(fields + 10 * i);
    }
}
```

## 关联API

- [本头文件的接口列表](asc_std_functional.md)
