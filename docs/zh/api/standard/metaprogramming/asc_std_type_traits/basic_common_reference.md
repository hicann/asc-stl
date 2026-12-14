# asc::std::basic_common_reference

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

`basic_common_reference`是用户特化的公共引用类型计算点，接收两个类型及其限定传播模板。

标准语义参考：[cppreference `type_traits`](https://en.cppreference.com/w/cpp/header/type_traits)。

## 声明

```cpp
namespace asc::std {
template <class T, class U, template <class> class TQual, template <class> class UQual, class = void>
struct basic_common_reference;
}  // namespace asc::std
```

## 约束说明

- 该主模板作为公共引用计算的定制点，默认不提供结果成员`type`；定制特化通过`TQual`和`UQual`表示相应引用/cv限定，并须满足公共引用语义。

## 调用示例

### Host 编程：为宽和高选取共享只读视图

两种标签共享尺寸基类。定制点保留输入的引用与 const，使 Host 在校验裁剪窗口时读取较短一边。

```cpp
#include <asc/std/type_traits>

struct Measure { int pixels; };
struct Width : Measure {};
struct Height : Measure {};

// The two own types share the Measure base class; the customization point preserves the references and cv-qualifiers of the inputs.
namespace asc::std {
template <template <class> class TQual, template <class> class UQual>
struct basic_common_reference<Width, Height, TQual, UQual> {
    using type = common_reference_t<TQual<Measure>, UQual<Measure>>;
};
template <template <class> class TQual, template <class> class UQual>
struct basic_common_reference<Height, Width, TQual, UQual> : basic_common_reference<Width, Height, UQual, TQual> {};
}  // namespace asc::std


bool verify_example()
{
    Width width{{7}};
    Height height{{4}};
    using Ref = asc::std::common_reference_t<const Width&, const Height&>;
    static_assert(asc::std::is_same_v<Ref, const Measure&>);
    Ref w = width;
    Ref h = height;
    return (w.pixels < h.pixels ? w.pixels : h.pixels) == 4;
}
```

## 关联API

- [本头文件的接口列表](asc_std_type_traits.md)
