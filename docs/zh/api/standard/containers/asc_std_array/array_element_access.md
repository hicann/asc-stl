# asc::std::array — `operator[]`, `front`, `back`, `data`, `elements`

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

非空数组的下标从 0 开始，front 和 back 分别引用下标 0 和 Size - 1 的元素。对于可写数组，可通过返回的引用或指针修改可写元素；对于 const 数组，返回的元素类型增加 const。当前实现的非空数组公开用于存储元素的成员 elements。零长度数组的 data() 返回空指针。

## 声明

```cpp
// Size > 0
T elements[Size];

// array<T, Size> and array<T, 0>
constexpr reference operator[](size_type index) noexcept;
constexpr const_reference operator[](size_type index) const noexcept;
constexpr reference front() noexcept;
constexpr const_reference front() const noexcept;
constexpr reference back() noexcept;
constexpr const_reference back() const noexcept;
constexpr pointer data() noexcept;
constexpr const_pointer data() const noexcept;
```

## 约束说明

使用下标前需保证 index < Size，读取首尾前需保证数组非空。两个特化均未提供 at()。元素自身带有 volatile 时，访问结果保留 volatile；上述成员函数仅可通过非 volatile 的数组对象调用。

## 调用示例

单个 AI Core 执行，out 指向全局内存中 7 个可写 int。三次写入把初始元素更新为 4、8、6。只读引用从同一存储区读取这些值。后续输出检查底层地址、零长度数组的两个 data 重载，以及元素带 volatile 时的引用与指针类型。预期输出为 `[4, 8, 6, 1, 1, 1, 1]`。

```cpp
#include <asc/std/array>
#include <asc/std/type_traits>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_array_array_element_access(__gm__ int* out)
{
    s::array<int, 3> values{{1, 2, 3}};
    const auto& read = values;
    values.front() = 4;
    values[1] = 8;
    values.back() = 6;
    out[0] = read.front();
    out[1] = read[1];
    out[2] = read.back();
    out[3] = values.data() == values.elements && read.data() == &read[0];
    s::array<int, 0> empty{};
    const auto& read_empty = empty;
    out[4] = empty.data() == nullptr && read_empty.data() == nullptr;
    s::array<volatile int, 1> v{{7}};
    const auto& cv = v;
    out[5] = s::is_same_v<decltype(v.front()), volatile int&>;
    out[6] = s::is_same_v<decltype(cv.data()), const volatile int*>;
}
```

## 关联API

- [本头文件的接口列表](asc_std_array.md)
