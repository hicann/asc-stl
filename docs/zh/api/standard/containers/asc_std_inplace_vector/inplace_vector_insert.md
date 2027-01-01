# asc::std::inplace_vector::insert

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

`asc::std::inplace_vector::insert` 在 `position` 之前插入元素，保持新元素及原有元素各自的相对顺序。

## 函数原型

所属类型为 [`inplace_vector<T, Capacity>`](inplace_vector.md)。下列声明位于类内。

### 原型1

```cpp
constexpr iterator insert(const_iterator position, const T& value);
```

### 原型2

```cpp
constexpr iterator insert(const_iterator position, T&& value);
```

### 原型3

```cpp
constexpr iterator insert(const_iterator position, size_type count, const T& value);
```

### 原型4

```cpp
template<class InputIt>
constexpr iterator insert(const_iterator position, InputIt first, InputIt last);
```

### 原型5

```cpp
constexpr iterator insert(const_iterator position, ::std::initializer_list<T> values);
```

## 参数说明

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `position` | 输入 | 当前容器的有效迭代器，可以是 `end()`。 |
| `value` | 输入 | 要复制或移动的元素。原型 3 复制此值 `count` 次。 |
| `count` | 输入 | 要插入的副本数量，可以为 0。 |
| `first, last` | 输入 | 同一输入迭代器类型的半开区间 `[first, last)`，支持单遍输入。 |
| `values` | 输入 | Host 标准库的初始化列表。 |

## 返回值说明

返回指向第一个新元素的 `iterator`。插入数量为 0 时返回与 `position` 对应的可写迭代器。

## 约束说明

- 从 C++17 起，仅在开启异常且能使用系统 `<stdexcept>` 的纯 Host 编译单元中提供。请勿定义 `asc_stl_lib_disable_exceptions`。freestanding 模式、AI Core SIMD、纯 SIMT 和毕昇混合编译单元均不提供此成员。
- 单值插入可复制或移动元素。按个数插入和初始化列表插入需要复制元素。原型 4 要求 `first` 和 `last` 为同一输入迭代器类型，能从解引用结果构造 `T`。源区间不能来自本容器。复制单个值或多个副本时，`value` 可以引用本容器中的元素。
- `position` 必须指向本容器的元素或等于 `end()`。检查位置时，若没有匹配的有效位置，则抛出 `std::out_of_range`。
- 容量不足时抛出 `std::bad_alloc`。对于前向迭代器，先检查剩余容量。对于单遍输入，抛出异常时迭代器可能已前进。若读取或构造失败，容器销毁本次追加的元素，恢复原长度并传播异常。
- 重排已有元素时，`T` 需要支持移动构造和移动赋值。若移动或赋值抛出异常，容器恢复原长度，但插入点及之后的元素值可能已经改变。
- 成功插入至少一个元素后，插入位置之前的引用和迭代器仍然有效。对于插入位置及其后的元素，请重新获取引用和迭代器，并重新获取尾后迭代器。

## 调用示例

将 2 和 3 插入 1 与 4 之间，再插入前缀 0、后缀 5 和首项的两个副本。最终序列为 `[0, 1, 2, 3, 4, 5, 0, 0]`。

```cpp
#include <asc/std/inplace_vector>

int main()
{
    asc::std::inplace_vector<int, 8> ids;
    ids.insert(ids.end(), {1, 4});
    const int gap[] = {2, 3};
    auto first = ids.insert(ids.begin() + 1, gap, gap + 2);
    if (first != ids.begin() + 1 || *first != 2)
        return 1;
    const int prefix = 0;
    ids.insert(ids.begin(), prefix);
    ids.insert(ids.end(), 5);
    ids.insert(ids.end(), 2, ids.front());
    const int expected[] = {0, 1, 2, 3, 4, 5, 0, 0};
    if (ids.size() != 8)
        return 2;
    for (unsigned i = 0; i < 8; ++i) {
        if (ids[i] != expected[i])
            return 3;
    }
    return 0;
}
```

## 关联API

- [`erase`](inplace_vector_erase.md)
- [`asc::std::inplace_vector`](inplace_vector.md)
- [本头文件的接口列表](asc_std_inplace_vector.md)
