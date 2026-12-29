# asc::std::array::at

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

头文件为 `<asc/std/array>`。

按下标访问数组元素。访问前会检查下标是否小于数组长度。

## 函数原型

以下为 `array` 的成员声明。

访问非常量数组。

```cpp
[[nodiscard]] constexpr reference at(size_type index);
```

访问常量数组。

```cpp
[[nodiscard]] constexpr const_reference at(size_type index) const;
```

## 参数说明

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `index` | 输入 | 从 0 开始的元素下标。 |

## 返回值说明

返回对应元素的引用。通过常量数组访问时返回只读引用。

## 约束说明

- 此接口从 C++17 起仅在开启异常且能使用系统 `<stdexcept>` 的纯 Host 编译单元中提供。请勿定义 `asc_stl_lib_disable_exceptions`。freestanding 模式、AI Core SIMD、纯 SIMT 和混合编译单元均不提供此接口。
- 若 `index >= size()`，则抛出 `std::out_of_range`。对于 `array<T, 0>`，两个重载对任何下标都会抛出该异常。

## 调用示例

将第二个维度改为 32，并通过常量引用读取。下标 2 越界，捕获异常后检查原值。

```cpp
#include <asc/std/array>
#include <stdexcept>

int main()
{
    asc::std::array<int, 2> dims{{16, 8}};
    dims.at(1) = 32;
    const auto& read = dims;
    try {
        dims.at(2) = 64;
    } catch (const std::out_of_range&) {
        return read.at(0) == 16 && read.at(1) == 32 ? 0 : 1;
    }
    return 2;
}
```

## 关联API

- [`array`](array.md)
- [数组元素访问](array_element_access.md)
- [本头文件的接口列表](asc_std_array.md)
