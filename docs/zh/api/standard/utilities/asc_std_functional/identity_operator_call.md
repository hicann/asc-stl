# asc::std::identity::`operator()`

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

`asc::std::identity::operator()`按`identity`的可用运算符规则处理当前对象及操作数。

标准语义参考：[cppreference `functional`](https://en.cppreference.com/w/cpp/header/functional)。

## 函数原型

所属类型：[`asc::std::identity`](identity.md)。

```cpp
// asc::std::identity 类内的声明节选；模板形参和其他成员由所属类提供。
template<class T> [[nodiscard]] constexpr T&& operator()(T&& value) const noexcept;
```

## 参数说明

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `T` | 被原样转发的实参类型；返回值保留cv限定和引用类别。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `T &&` | 返回函数对象按所选实参调用得到的结果。 |

## 约束说明

- 同时提供指定类型形式和透明调用形式。
- 返回的引用、指针或非拥有包装器不延长被引用对象的生命周期。使用时须保证该对象仍存活；对象销毁或其值存储生命周期结束后不得继续访问。

## 调用示例

### SIMT 编程：保留未校准的基准通道

 每个样本分别应用该函数对象。 示例中输入与参数的绝对值均不超过 32767。

```cpp
#include <asc/std/functional>

namespace functional_identity_operator_call {
CANN_ASC_STL_API int apply(int x, int y)
{
    return asc::std::identity{}(x);
}
}

__global__ void apply_identity_operator_call(const int* input, const int* parameter, int* output, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i < count) {
        output[i] = functional_identity_operator_call::apply(input[i], parameter[i]);
    }
}
```

## 关联API

- [`asc::std::identity`](identity.md)
- [本头文件的接口列表](asc_std_functional.md)
