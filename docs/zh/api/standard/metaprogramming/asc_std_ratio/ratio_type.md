# asc::std::ratio::type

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

头文件路径为：`<asc/std/ratio>`。

`asc::std::ratio::type`以约分后的 `num` 和 `den` 为模板实参，得到比例的标准化类型。

标准语义参考：[cppreference `ratio`](https://en.cppreference.com/w/cpp/header/ratio)。

## 声明

所属类型：[`asc::std::ratio`](ratio.md)。

```cpp
// asc::std::ratio 类内声明。
using type = ratio<num, den>;
```

## 约束说明

分母必须非零。此实现先取分子和分母的绝对值，再约分，因此两项模板实参都不能是 `INTMAX_MIN`。结果的分母总是正数。

## 调用示例

单核调用时，`out` 至少容纳 5 个 `int`。嵌套类型 type 使用约分后的两个整数重新组成 ratio。6/−8 与 −3/4 数值相同，但原始模板实参不同，原始类型和约分类型也不同。零值的约分类型是 ratio<0,1>。重复归约不再改变类型。ratio_equal 比较分数的数值，因此对原始和归约类型返回真。预期写入 `[1, 0, 1, 1, 1]`。

```cpp
#include <asc/std/ratio>
#include <asc/std/type_traits>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_ratio_ratio_type(__gm__ int* out)
{
    using input = s::ratio<6, -8>;
    using reduced = input::type;
    out[0] = s::is_same_v<reduced, s::ratio<-3, 4>>;
    out[1] = s::is_same_v<input, reduced>;
    out[2] = s::is_same_v<s::ratio<0, -8>::type, s::ratio<0>>;
    out[3] = s::is_same_v<reduced::type, reduced>;
    out[4] = s::ratio_equal<input, reduced>::value;
}
```

## 关联API

- [`asc::std::ratio`](ratio.md)
- [本头文件的接口列表](asc_std_ratio.md)
