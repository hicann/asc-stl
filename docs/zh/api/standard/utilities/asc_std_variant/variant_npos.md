# asc::std::variant_npos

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

头文件路径为：`<asc/std/variant>`。

`asc::std::variant_npos`表示无活动备选项的索引值。

标准语义参考：[cppreference `variant`](https://en.cppreference.com/w/cpp/header/variant)。

## 声明

```cpp
namespace asc::std {
inline constexpr size_t variant_npos = static_cast<size_t>(-1);
}
```

## 约束说明

- `index()`在对象没有活动备选项时返回该哨兵值，例如Host切换备选项的构造抛出异常之后。

- Device侧备选类型以及所选构造、赋值和交换操作必须不抛出异常。

## 调用示例

### Host · 处理 Host 描述符切换失败

在 Host 将整型布局切换为经过校验的宽度对象。宽度 0 触发构造异常。捕获后检查无活动分支的索引，再恢复到可用的整型布局。

```cpp
#include <asc/std/variant>

struct InvalidLayout {};
struct CheckedWidth {
    explicit CheckedWidth(int width)
    {
        if (width <= 0) {
            throw InvalidLayout{};
        }
    }
};

bool recover_host_layout_variant_npos()
{
    asc::std::variant<int, CheckedWidth> layout(8);
    try {
        layout.emplace<1>(0);
        return false;
    } catch (const InvalidLayout&) {
        const bool missing = layout.valueless_by_exception() && layout.index() == asc::std::variant_npos;
        layout.emplace<0>(4);
        return missing && asc::std::get<int>(layout) == 4;
    }
}
```

## 关联API

- [本头文件的接口列表](asc_std_variant.md)
