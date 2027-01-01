# asc::std::inplace_vector::at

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

头文件为 `<asc/std/inplace_vector>`。

`asc::std::inplace_vector::at` 按下标访问元素，访问前检查当前长度。

## 函数原型

所属类型为 [`inplace_vector<T, Capacity>`](inplace_vector.md)。下列声明位于类内。

### 原型1

```cpp
[[nodiscard]] constexpr reference at(size_type index);
```

### 原型2

```cpp
[[nodiscard]] constexpr const_reference at(size_type index) const;
```

## 参数说明

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `index` | 输入 | 从 0 开始的下标，以 `size()` 为上界，不含上界。 |

## 返回值说明

可写容器返回 `T&`，常量容器返回 `const T&`。引用指向容器中的原元素。

## 约束说明

- 从 C++17 起，仅在开启异常且能使用系统 `<stdexcept>` 的纯 Host 编译单元中提供。请勿定义 `asc_stl_lib_disable_exceptions`。freestanding 模式、AI Core SIMD、纯 SIMT 和毕昇混合编译单元均不提供此成员。
- 若 `index >= size()`，即使还有剩余容量也会抛出 `std::out_of_range`。空容器的任何下标都越界。
- 返回的引用指向容器中的元素。元素销毁或所在位置因插入、删除而失效后，不能继续使用原引用。

## 调用示例

容量为 4 的容器只存了一个值。把首项改为 32，向下标 1 写入时捕获越界异常，再通过常量引用检查首项。

```cpp
#include <asc/std/inplace_vector>
#include <stdexcept>

int main()
{
    asc::std::inplace_vector<int, 4> widths;
    widths.push_back(16);
    widths.at(0) = 32;
    const auto& read = widths;
    try {
        widths.at(1) = 64;
    } catch (const std::out_of_range&) {
        return read.at(0) == 32 && read.size() == 1 ? 0 : 1;
    }
    return 2;
}
```

## 关联API

- [`operator[]`](inplace_vector_operator_subscript.md)
- [`asc::std::inplace_vector`](inplace_vector.md)
- [本头文件的接口列表](asc_std_inplace_vector.md)
