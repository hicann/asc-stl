# asc::std::is_constant_evaluated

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

`asc::std::is_constant_evaluated`判断当前调用是否处于常量求值期间。

标准语义参考：[cppreference `type_traits`](https://en.cppreference.com/w/cpp/header/type_traits)。

## 函数原型

```cpp
namespace asc::std {
[[nodiscard]] constexpr bool is_constant_evaluated() noexcept;
} // namespace asc::std
```

## 参数说明

无参数。

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `bool` | 条件成立时返回`true`，否则返回`false`。 |

## 约束说明

- 优先使用编译器内建能力。
- 编译器没有对应内建能力时，本实现保守返回`false`，不能识别常量求值；该回退不具备完整的标准检测语义。

## 调用示例

### SIMT 编程：复用编译期和运行期步长计算

一维网格分摊左右输入。每个有效线程读取同一位置的两个数值，按示例中的类型规则写回该记录的结果。

```cpp
#include <asc/std/type_traits>

namespace traits_is_constant_evaluated {
template<class T>
CANN_ASC_STL_API constexpr T evaluate(T x, T y)
{
    return asc::std::is_constant_evaluated() ? x * T(2) : x + x;
}
}

__global__ void run_is_constant_evaluated(const int* left, const int* right,
                          int* output, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i < count) {
        output[i] = traits_is_constant_evaluated::evaluate(left[i], right[i]);
    }
}
```

## 关联API

- [本头文件的接口列表](asc_std_type_traits.md)
