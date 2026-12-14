# asc::std::is_polymorphic_v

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

`asc::std::is_polymorphic_v`在编译期判断多态类型，以bool变量模板形式提供结果。

标准语义参考：[cppreference `type_traits`](https://en.cppreference.com/w/cpp/header/type_traits)。

## 声明

以下声明摘要用公开特征类的`value`表示等价的常量值。

```cpp
namespace asc::std {
template<class T>
inline constexpr bool is_polymorphic_v = is_polymorphic<T>::value;
} // namespace asc::std
```

## 约束说明

- 提供特征类和 _v辅助形式。

## 调用示例

### Host 编程：管理 Host 侧校准策略

在 Host 建立算子前检查多态策略接口，然后通过基类调用具体校准策略。

```cpp
#include <asc/std/type_traits>

struct Policy {
    virtual ~Policy() = default;
    virtual int apply(int x) const = 0;
};

bool verify_example()
{
    struct Gain final : Policy {
        int apply(int x) const override { return x * 2; }
    };
    static_assert(asc::std::is_polymorphic_v<Policy>);
    const Gain gain{};
    const Policy* active = &gain;
    return active->apply(3) == 6 && active->apply(-2) == -4;
}
```

## 关联API

- [本头文件的接口列表](asc_std_type_traits.md)
