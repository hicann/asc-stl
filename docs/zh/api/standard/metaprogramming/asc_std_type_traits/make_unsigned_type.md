# asc::std::make_unsigned::type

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

头文件路径为：`<asc/std/type_traits>`。

`asc::std::make_unsigned::type`提供该类型特征、映射或适配器计算出的成员类型。

标准语义参考：[cppreference `type_traits`](https://en.cppreference.com/w/cpp/header/type_traits)。

## 声明

所属类型：[`asc::std::make_unsigned`](make_unsigned.md)。

```cpp
// asc::std::make_unsigned 类内的声明节选；模板形参和其他成员由所属类提供。
using type = make_unsigned_t<T>;
```

## 约束说明

- `T`须为除`bool`以外的整型或枚举类型，并存在相应宽度的无符号结果类型；不能使用浮点、指针或`void`。
- 转换保留输入类型的`const`和`volatile`限定；它改变的是类型，不执行数值转换。

## 调用示例

### SIMT 编程：提取无符号通道掩码

一维网格分摊左右输入。每个有效线程读取同一位置的两个数值，写回按位与的结果。

```cpp
#include <asc/std/type_traits>

namespace traits_make_unsigned_type {
template<class T>
CANN_ASC_STL_API T evaluate(T x, T y)
{
    using Code = typename asc::std::make_unsigned<int>::type;
    const Code block = static_cast<Code>(x);
    return block & static_cast<Code>(y);
}
}

__global__ void run_make_unsigned_type(const unsigned* left, const unsigned* right,
                          unsigned* output, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i < count) {
        output[i] = traits_make_unsigned_type::evaluate(left[i], right[i]);
    }
}
```

## 关联API

- [`asc::std::make_unsigned`](make_unsigned.md)
- [本头文件的接口列表](asc_std_type_traits.md)
