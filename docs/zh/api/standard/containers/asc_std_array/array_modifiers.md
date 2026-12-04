# asc::std::array — `fill`, `swap`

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

fill 把 value 赋给每个元素，返回 void。成员 swap 逐项交换两个数组的元素，这两个数组的元素类型和长度须相同。原先指向其中一个数组的指针仍指向该数组，并可读取交换后的值。

## 声明

```cpp
// array<T, Size>, Size > 0
constexpr void fill(const T& value);
constexpr void swap(array& other) noexcept(is_nothrow_swappable_v<T>);

// array<T, 0>
constexpr void fill(const T& value) noexcept;
constexpr void swap(array& other) noexcept;

// namespace asc::std
template<class T, size_t Size, enable_if_t<Size == 0 || is_nothrow_swappable_v<T>, int> = 0>
constexpr void swap(array<T, Size>& left, array<T, Size>& right) noexcept(noexcept(left.swap(right)));
```

## 约束说明

非空数组的专用自由函数 swap 要求元素交换不会抛出异常；零长度数组的该重载可参与匹配。零长度特化的两个成员操作对非 const 元素均为空操作，对 const 元素调用会触发编译期检查。

## 调用示例

单个 AI Core 执行，out 指向全局内存中 7 个可写 int。填充后 a 的两个元素均为 7。成员交换后，先前指向 a 的指针读到 8，b 的两个元素均为 7。数组的自由函数重载再次交换，恢复原来的值。对两个零长度数组填充和交换后，两者仍为空。预期输出为 `[7, 7, 8, 14, 7, 9, 1]`。

```cpp
#include <asc/std/array>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_array_array_modifiers(__gm__ int* out)
{
    s::array<int, 2> a{{1, 2}}, b{{8, 9}};
    int* first = a.data();
    a.fill(7);
    out[0] = a[0];
    out[1] = a[1];
    a.swap(b);
    out[2] = *first;
    out[3] = b[0] + b[1];
    s::swap<int, 2>(a, b);
    out[4] = *first;
    out[5] = b.back();
    s::array<int, 0> e{}, f{};
    e.fill(4);
    e.swap(f);
    s::swap<int, 0>(e, f);
    out[6] = e.empty() && f.empty();
}
```

## 关联API

- [本头文件的接口列表](asc_std_array.md)
