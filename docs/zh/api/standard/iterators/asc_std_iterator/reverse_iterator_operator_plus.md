# asc::std::reverse_iterator::`operator+`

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

头文件路径为：`<asc/std/iterator>`。

`asc::std::reverse_iterator::operator+`按该类型定义的加法或位移规则产生新值。

标准语义参考：[cppreference `iterator`](https://en.cppreference.com/w/cpp/header/iterator)。

## 函数原型

所属类型：[`asc::std::reverse_iterator`](reverse_iterator.md)。

```cpp
// asc::std::reverse_iterator 类内的声明节选；模板形参和其他成员由所属类提供。
constexpr reverse_iterator<Iter> operator+(difference_type count) const;
```

### 对称非成员形式

```cpp
friend constexpr reverse_iterator operator+(difference_type count, const reverse_iterator& value);
```

这是`reverse_iterator<Iter>`类内的隐藏友元声明，使用count+value调用，不是成员函数。

## 参数说明

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `count` | 输入 | 参与操作的元素数量。 |

对称形式的count为有符号距离，value为源适配器的const引用；返回与value+count相同的新适配器，不改变value。底层须支持对应随机访问位移。

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `reverse_iterator<Iter>` | 返回按指定距离移动后的新迭代器，原迭代器保持不变。 |

## 约束说明

- 底层迭代器须支持双向遍历；随机访问成员还要求底层支持对应位移或下标运算。
- 反向迭代器访问`base()`之前的元素，解引用或箭头访问要求该前一位置有效。
- 适配器不拥有底层范围；返回引用或指针的寿命受底层对象约束。

## 调用示例

以下Host示例在对象有效期间检查调用结果。

```cpp
#include <asc/std/iterator>

bool example()
{
    int values[] = {2, 4, 6, 8};
    asc::std::reverse_iterator<int*> iterator(values + 4);
    auto result = iterator + 1;
    auto symmetric = 1 + iterator;
    return *result == 6 && *iterator == 8 && symmetric.base() == result.base();
}
```

## 关联API

- [`asc::std::reverse_iterator`](reverse_iterator.md)
- [本头文件的接口列表](asc_std_iterator.md)
