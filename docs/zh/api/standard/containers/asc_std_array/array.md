# asc::std::array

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

头文件路径为：`<asc/std/array>`。

`asc::std::array`连续保存编译期固定数量的元素。

标准语义参考：[cppreference `array`](https://en.cppreference.com/w/cpp/header/array)。

## 声明

```cpp
namespace asc::std {
template<class T, size_t Size> struct array;
template<class T> struct array<T, 0>;

template<class T, class... Args, enable_if_t<(is_same_v<T, Args> && ...), int> = 0>
array(T, Args...) -> array<T, 1 + sizeof...(Args)>;
} // namespace asc::std
```

## 约束说明

- `Size`是编译期元素数量，可以为0。`Size == 0`时没有可访问的元素，不能调用下标、`front`、`back`或`get`访问元素。
- `Size > 0`时，`T`须能作为内建数组的元素类型；填充、比较和交换等操作还要求`T`支持相应的元素操作。
- 元素存储位于`array`对象内部，不由容器动态分配；元素类型自身的资源操作仍由`T`决定。
- 异常规格以各操作的声明为准。例如，非空数组的`fill`未声明`noexcept`，成员`swap`的`noexcept`取决于元素是否可无异常交换。Device侧使用的元素操作须不抛出异常。

## 调用示例

`out` 指向可容纳 13 个 `int` 的全局内存。模板实参明确指定元素类型 int 和长度 3。正向和反向半开区间的长度都是 3。通过可写引用改动首、中、尾元素后，常量引用读到同一组 3、5、8。成员 swap 和自由函数 swap 各交换一次。零长数组可填充或交换，不能解引用。预期写入 `[3, 10, 3, 3, 3, 16, 16, 3, 3, 3, -1, 8, 1]`。

```cpp
#include <asc/std/array>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_array_array(__gm__ int* out)
{
    s::array<int, 3> values{{2, 4, 6}};
    const auto& read = values;
    out[0] = values.max_size();
    out[1] = read[0] + *read.cbegin() + *read.crbegin();
    out[2] = read.end() - read.begin();
    out[3] = read.cend() - read.cbegin();
    out[4] = read.crend() - read.crbegin();
    values.front() = 3;
    values.back() = 8;
    values[1] = 5;
    out[5] = *values.begin() + *values.rbegin() + values.data()[1];
    out[6] = read.front() + read.back() + read.data()[1];
    out[7] = values.end() - values.begin();
    out[8] = values.rend() - values.rbegin();
    out[9] = read.rend() - read.rbegin();
    s::array<int, 3> other{};
    other.fill(-1);
    values.swap(other);
    out[10] = read.front();
    s::swap(values, other);
    out[11] = read.back();
    s::array<int, 0> empty{}, also_empty{};
    empty.fill(9);
    empty.swap(also_empty);
    out[12] = empty.empty() && empty.size() == 0 && empty.begin() == empty.end();
}
```

预期编译失败。在当前版本中，array 的类模板实参推导指引只可在 Host 使用。AI Core Kernel 应像上例一样写出元素类型和长度。

```cpp
#include <asc/std/array>

namespace s = asc::std;

extern "C" __global__ __vector__ void rejected_example_array_array(__gm__ int* out)
{
    s::array values{2, 4, 6};
    out[0] = values[0];
}
```

## 关联API

- [`value_type`, `size_type`, `difference_type`, `reference`, `const_reference`, `pointer`, `const_pointer`, `iterator`, `const_iterator`, `reverse_iterator`, `const_reverse_iterator`](array_member_types.md)
- [`operator[]`, `front`, `back`, `data`, `elements`](array_element_access.md)
- [`begin`, `end`, `cbegin`, `cend`, `rbegin`, `rend`, `crbegin`, `crend`](array_iterators.md)
- [`empty`, `size`, `max_size`](array_capacity.md)
- [`fill`, `swap`](array_modifiers.md)

- [本头文件的接口列表](asc_std_array.md)

[完整使用示例](../../../../../../examples/standard/array_statistics/README.md)。
