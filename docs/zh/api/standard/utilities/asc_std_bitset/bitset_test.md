# asc::std::bitset::test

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

头文件为 `<asc/std/bitset>`。

检查指定位是否为 1，并区分越界和未置位。

从 C++17 起支持纯 Host 编译，须提供系统头 `<stdexcept>` 并开启异常。定义 `asc_stl_lib_disable_exceptions` 或启用 freestanding 时，此接口不可用。AI Core SIMD、纯 SIMT 和毕昇混合编译单元也不提供此接口。

## 函数原型

下列声明位于 `bitset` 类内。

```cpp
constexpr bool test(size_t position) const;
```

## 参数说明

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `position` | 输入 | 从 0 开始的位置。 |

## 返回值说明

置位返回 `true`，否则返回 `false`。

## 约束说明

位置 0 为最低位。`position >= Size` 时抛出 `std::out_of_range`，位集合保持不变。`Size == 0` 时所有位置均越界。`Size == 0` 时所有位置均越界。

## 调用示例

### Host

检查置位与未置位两种结果。

```cpp
#include <asc/std/bitset>

int main()
{
    asc::std::bitset<4> mask;
    mask.set(2);
    return mask.test(2) && !mask.test(1) ? 0 : 1;
}
```

## 关联API

- [`bitset`](bitset.md)
- [`bitset::set`](bitset_set_position.md)
- [本头文件的接口列表](asc_std_bitset.md)
