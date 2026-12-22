# asc::std::get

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

头文件路径为：`<asc/std/array>`、`<asc/std/tuple>`、`<asc/std/utility>`、`<asc/std/variant>`、`<asc/std/complex>`、`<asc/std/ranges>`。

对 `array<T, Size>`，`get<Index>(a)` 返回第 `Index` 个元素的引用，要求 `Index < Size`。可写左值、只读左值、可写右值和只读右值分别返回 `T&`、`const T&`、`T&&` 和 `const T&&`。

`tuple` 和 `pair` 均可按索引或类型取元素。按类型访问时，`tuple` 取第一个匹配元素，`pair` 要求类型唯一。`complex<float>` 可按索引取实部或虚部。`variant` 的索引或类型必须与当前保存的值匹配，匹配失败会触发 trap。需要先判断时使用 `get_if`。整数序列按值返回常量，子范围按值返回起点或终点。

标准语义参考：[cppreference `array`](https://en.cppreference.com/w/cpp/header/array)。

## 函数原型

### 原型1

```cpp
namespace asc::std {
template<class T1, class ...Args> constexpr T1&& get(tuple<Args...>&& value) noexcept;
} // namespace asc::std
```

此原型对应头文件：`<asc/std/tuple>`。

### 原型2

```cpp
namespace asc::std {
template<class T1, class ...Args> constexpr T1& get(tuple<Args...>& value) noexcept;
} // namespace asc::std
```

此原型对应头文件：`<asc/std/tuple>`。

### 原型3

```cpp
namespace asc::std {
template<class T1, class ...Args> constexpr const T1&& get(const tuple<Args...>&& value) noexcept;
} // namespace asc::std
```

此原型对应头文件：`<asc/std/tuple>`。

### 原型4

```cpp
namespace asc::std {
template<class T1, class ...Args> constexpr const T1& get(const tuple<Args...>& value) noexcept;
} // namespace asc::std
```

此原型对应头文件：`<asc/std/tuple>`。

### 原型5

```cpp
namespace asc::std {
template<class T1, class T2> constexpr T1&& get(pair<T1, T2>&& value) noexcept;
} // namespace asc::std
```

此原型对应头文件：`<asc/std/utility>`。

### 原型6

```cpp
namespace asc::std {
template<class T1, class T2> constexpr T1&& get(pair<T2, T1>&& value) noexcept;
} // namespace asc::std
```

此原型对应头文件：`<asc/std/utility>`。

### 原型7

```cpp
namespace asc::std {
template<class T1, class T2> constexpr T1& get(pair<T1, T2>& value) noexcept;
} // namespace asc::std
```

此原型对应头文件：`<asc/std/utility>`。

### 原型8

```cpp
namespace asc::std {
template<class T1, class T2> constexpr T1& get(pair<T2, T1>& value) noexcept;
} // namespace asc::std
```

此原型对应头文件：`<asc/std/utility>`。

### 原型9

```cpp
namespace asc::std {
template<class T1, class T2> constexpr const T1&& get(const pair<T1, T2>&& value) noexcept;
} // namespace asc::std
```

此原型对应头文件：`<asc/std/utility>`。

### 原型10

```cpp
namespace asc::std {
template<class T1, class T2> constexpr const T1&& get(const pair<T2, T1>&& value) noexcept;
} // namespace asc::std
```

此原型对应头文件：`<asc/std/utility>`。

### 原型11

```cpp
namespace asc::std {
template<class T1, class T2> constexpr const T1& get(const pair<T1, T2>& value) noexcept;
} // namespace asc::std
```

此原型对应头文件：`<asc/std/utility>`。

### 原型12

```cpp
namespace asc::std {
template<class T1, class T2> constexpr const T1& get(const pair<T2, T1>& value) noexcept;
} // namespace asc::std
```

此原型对应头文件：`<asc/std/utility>`。

### 原型13

```cpp
namespace asc::std {
template<size_t Index, class T> [[nodiscard]] constexpr T&& get(complex<T>&& value) noexcept;
} // namespace asc::std
```

此原型对应头文件：`<asc/std/tuple>`。

### 原型14

```cpp
namespace asc::std {
template<size_t Index, class T> [[nodiscard]] constexpr T& get(complex<T>& value) noexcept;
} // namespace asc::std
```

此原型对应头文件：`<asc/std/tuple>`。

### 原型15

```cpp
namespace asc::std {
template<size_t Index, class T> [[nodiscard]] constexpr const T&& get(const complex<T>&& value) noexcept;
} // namespace asc::std
```

此原型对应头文件：`<asc/std/tuple>`。

### 原型16

```cpp
namespace asc::std {
template<size_t Index, class T> [[nodiscard]] constexpr const T& get(const complex<T>& value) noexcept;
} // namespace asc::std
```

此原型对应头文件：`<asc/std/tuple>`。

### 原型17

```cpp
namespace asc::std {
template<size_t Index, class ...T> constexpr const tuple_element_t<Index, tuple<T...>>&& get(const tuple<T...>&& value) noexcept;
} // namespace asc::std
```

此原型对应头文件：`<asc/std/tuple>`。

### 原型18

```cpp
namespace asc::std {
template<size_t Index, class ...T> constexpr const tuple_element_t<Index, tuple<T...>>& get(const tuple<T...>& value) noexcept;
} // namespace asc::std
```

此原型对应头文件：`<asc/std/tuple>`。

### 原型19

```cpp
namespace asc::std {
template<size_t Index, class ...T> constexpr tuple_element_t<Index, tuple<T...>>&& get(tuple<T...>&& value) noexcept;
} // namespace asc::std
```

此原型对应头文件：`<asc/std/tuple>`。

### 原型20

```cpp
namespace asc::std {
template<size_t Index, class ...T> constexpr tuple_element_t<Index, tuple<T...>>& get(tuple<T...>& value) noexcept;
} // namespace asc::std
```

此原型对应头文件：`<asc/std/tuple>`。

### 原型21

```cpp
namespace asc::std {
template<size_t Index, class T1, class T2> constexpr const tuple_element_t<Index, pair<T1, T2>>&& get(const pair<T1, T2>&& value) noexcept;
} // namespace asc::std
```

此原型对应头文件：`<asc/std/utility>`。

### 原型22

```cpp
namespace asc::std {
template<size_t Index, class T1, class T2> constexpr const tuple_element_t<Index, pair<T1, T2>>& get(const pair<T1, T2>& value) noexcept;
} // namespace asc::std
```

此原型对应头文件：`<asc/std/utility>`。

### 原型23

```cpp
namespace asc::std {
template<size_t Index, class T1, class T2> constexpr tuple_element_t<Index, pair<T1, T2>>&& get(pair<T1, T2>&& value) noexcept;
} // namespace asc::std
```

此原型对应头文件：`<asc/std/utility>`。

### 原型24

```cpp
namespace asc::std {
template<size_t Index, class T1, class T2> constexpr tuple_element_t<Index, pair<T1, T2>>& get(pair<T1, T2>& value) noexcept;
} // namespace asc::std
```

此原型对应头文件：`<asc/std/utility>`。

### 原型25

```cpp
namespace asc::std {
template<size_t Index, class T, size_t Size> constexpr T&& get(array<T, Size>&& value) noexcept;
} // namespace asc::std
```

此原型对应头文件：`<asc/std/array>`。

### 原型26

```cpp
namespace asc::std {
template<size_t Index, class T, size_t Size> constexpr T& get(array<T, Size>& value) noexcept;
} // namespace asc::std
```

此原型对应头文件：`<asc/std/array>`。

### 原型27

```cpp
namespace asc::std {
template<size_t Index, class T, size_t Size> constexpr const T&& get(const array<T, Size>&& value) noexcept;
} // namespace asc::std
```

此原型对应头文件：`<asc/std/array>`。

### 原型28

```cpp
namespace asc::std {
template<size_t Index, class T, size_t Size> constexpr const T& get(const array<T, Size>& value) noexcept;
} // namespace asc::std
```

此原型对应头文件：`<asc/std/array>`。

### 原型29

```cpp
namespace asc::std {
template<size_t Index, class... Types>
constexpr decltype(auto) get(variant<Types...>& value);
}
```

此原型对应公开头文件：`<asc/std/variant>`。

### 原型30

```cpp
namespace asc::std {
template<size_t Index, class... Types>
constexpr decltype(auto) get(const variant<Types...>& value);
}
```

此原型对应公开头文件：`<asc/std/variant>`。

### 原型31

```cpp
namespace asc::std {
template<size_t Index, class... Types>
constexpr decltype(auto) get(variant<Types...>&& value);
}
```

此原型对应公开头文件：`<asc/std/variant>`。

### 原型32

```cpp
namespace asc::std {
template<size_t Index, class... Types>
constexpr decltype(auto) get(const variant<Types...>&& value);
}
```

此原型对应公开头文件：`<asc/std/variant>`。

### 原型33

```cpp
namespace asc::std {
template<class T, class... Types>
constexpr decltype(auto) get(variant<Types...>& value);
}
```

此原型对应公开头文件：`<asc/std/variant>`。

### 原型34

```cpp
namespace asc::std {
template<class T, class... Types>
constexpr decltype(auto) get(const variant<Types...>& value);
}
```

此原型对应公开头文件：`<asc/std/variant>`。

### 原型35

```cpp
namespace asc::std {
template<class T, class... Types>
constexpr decltype(auto) get(variant<Types...>&& value);
}
```

此原型对应公开头文件：`<asc/std/variant>`。

### 原型36

```cpp
namespace asc::std {
template<class T, class... Types>
constexpr decltype(auto) get(const variant<Types...>&& value);
}
```

此原型对应公开头文件：`<asc/std/variant>`。

### 按值返回的重载

整数序列的重载由 `<asc/std/utility>` 提供。Index 从 0 开始且必须小于 Values 的数量，返回序列中对应的 T 值。子范围的两个重载由 `<asc/std/ranges>` 提供，也可通过 `asc::std::get` 调用。Index 为 0 时返回起点迭代器，为 1 时返回终点。通过常量引用取起点要求迭代器可复制。示出 C++20 的约束写法，C++17 提供相同索引约束。

```cpp
namespace asc::std {
template<size_t Index, class T, T... Values>
constexpr T get(integer_sequence<T, Values...>) noexcept;
}

namespace asc::std::ranges {
template<size_t Index, class Iter, class Sent, subrange_kind Kind>
    requires ((Index == 0 && copyable<Iter>) || Index == 1)
constexpr auto get(const subrange<Iter, Sent, Kind>& value);

template<size_t Index, class Iter, class Sent, subrange_kind Kind>
    requires (Index < 2)
constexpr auto get(subrange<Iter, Sent, Kind>&& value);
}
```

## 参数说明

### 原型1的参数

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `T1` | 目标类型须在元组中至少出现一次。重复时取第一个匹配元素。 |
| `Args` | tuple各元素的类型列表。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入/输出 | 待按类型访问的tuple对象；返回其中类型为T1的元素的右值引用，可被移动。 |

### 原型2的参数

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `T1` | 目标类型须在元组中至少出现一次。重复时取第一个匹配元素。 |
| `Args` | tuple各元素的类型列表。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入/输出 | 待按类型访问的tuple对象；返回其中类型为T1的元素的引用。 |

### 原型3的参数

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `T1` | 目标类型须在元组中至少出现一次。重复时取第一个匹配元素。 |
| `Args` | tuple各元素的类型列表。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入 | 待按类型访问的只读tuple对象；返回其中类型为T1的元素的常量右值引用。 |

### 原型4的参数

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `T1` | 目标类型须在元组中至少出现一次。重复时取第一个匹配元素。 |
| `Args` | tuple各元素的类型列表。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入 | 待按类型访问的只读tuple对象；返回其中类型为T1的元素的常量引用。 |

### 原型5的参数

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `T1` | 按类型访问的目标成员类型；须与pair某一成员的类型一致。 |
| `T2` | pair另一成员的类型。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入/输出 | 待按类型访问的pair对象；返回其中类型为T1的成员的右值引用，可被移动。 |

### 原型6的参数

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `T1` | 按类型访问的目标成员类型；须与pair某一成员的类型一致。 |
| `T2` | pair另一成员的类型。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入/输出 | 待按类型访问的pair对象；返回其中类型为T1的成员的右值引用，可被移动。 |

### 原型7的参数

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `T1` | 按类型访问的目标成员类型；须与pair某一成员的类型一致。 |
| `T2` | pair另一成员的类型。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入/输出 | 待按类型访问的pair对象；返回其中类型为T1的成员的引用。 |

### 原型8的参数

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `T1` | 按类型访问的目标成员类型；须与pair某一成员的类型一致。 |
| `T2` | pair另一成员的类型。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入/输出 | 待按类型访问的pair对象；返回其中类型为T1的成员的引用。 |

### 原型9的参数

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `T1` | 按类型访问的目标成员类型；须与pair某一成员的类型一致。 |
| `T2` | pair另一成员的类型。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入 | 待按类型访问的只读pair对象；返回其中类型为T1的成员的常量右值引用。 |

### 原型10的参数

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `T1` | 按类型访问的目标成员类型；须与pair某一成员的类型一致。 |
| `T2` | pair另一成员的类型。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入 | 待按类型访问的只读pair对象；返回其中类型为T1的成员的常量右值引用。 |

### 原型11的参数

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `T1` | 按类型访问的目标成员类型；须与pair某一成员的类型一致。 |
| `T2` | pair另一成员的类型。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入 | 待按类型访问的只读pair对象；返回其中类型为T1的成员的常量引用。 |

### 原型12的参数

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `T1` | 按类型访问的目标成员类型；须与pair某一成员的类型一致。 |
| `T2` | pair另一成员的类型。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入 | 待按类型访问的只读pair对象；返回其中类型为T1的成员的常量引用。 |

### 原型13的参数

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `Index` | complex成员选择，编译期常量；0取实部，1取虚部。 |
| `T` | complex的标量类型，即实部与虚部的类型。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入/输出 | 待访问实部或虚部的complex对象；Index为0取实部、为1取虚部，返回右值引用。 |

### 原型14的参数

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `Index` | complex成员选择，编译期常量；0取实部，1取虚部。 |
| `T` | complex的标量类型，即实部与虚部的类型。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入/输出 | 待访问实部或虚部的complex对象；Index为0取实部、为1取虚部。 |

### 原型15的参数

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `Index` | complex成员选择，编译期常量；0取实部，1取虚部。 |
| `T` | complex的标量类型，即实部与虚部的类型。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入 | 待访问实部或虚部的只读complex对象；Index为0取实部、为1取虚部，返回常量右值引用。 |

### 原型16的参数

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `Index` | complex成员选择，编译期常量；0取实部，1取虚部。 |
| `T` | complex的标量类型，即实部与虚部的类型。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入 | 待访问实部或虚部的只读complex对象；Index为0取实部、为1取虚部。 |

### 原型17的参数

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `Index` | 目标元素下标，编译期常量；须满足Index < sizeof...(T)。 |
| `T` | tuple各元素的类型列表。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入 | 待按下标访问的只读tuple对象；返回第Index个元素的常量右值引用。 |

### 原型18的参数

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `Index` | 目标元素下标，编译期常量；须满足Index < sizeof...(T)。 |
| `T` | tuple各元素的类型列表。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入 | 待按下标访问的只读tuple对象；返回第Index个元素的常量引用。 |

### 原型19的参数

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `Index` | 目标元素下标，编译期常量；须满足Index < sizeof...(T)。 |
| `T` | tuple各元素的类型列表。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入/输出 | 待按下标访问的tuple对象；返回第Index个元素的右值引用，可被移动。 |

### 原型20的参数

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `Index` | 目标元素下标，编译期常量；须满足Index < sizeof...(T)。 |
| `T` | tuple各元素的类型列表。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入/输出 | 待按下标访问的tuple对象；返回第Index个元素的引用。 |

### 原型21的参数

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `Index` | 目标成员下标，编译期常量；0取first，1取second。 |
| `T1` | pair第一成员（first）的类型。 |
| `T2` | pair第二成员（second）的类型。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入 | 待按下标访问的只读pair对象；Index为0取first、为1取second，返回常量右值引用。 |

### 原型22的参数

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `Index` | 目标成员下标，编译期常量；0取first，1取second。 |
| `T1` | pair第一成员（first）的类型。 |
| `T2` | pair第二成员（second）的类型。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入 | 待按下标访问的只读pair对象；Index为0取first、为1取second。 |

### 原型23的参数

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `Index` | 目标成员下标，编译期常量；0取first，1取second。 |
| `T1` | pair第一成员（first）的类型。 |
| `T2` | pair第二成员（second）的类型。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入/输出 | 待按下标访问的pair对象；Index为0取first、为1取second，返回右值引用。 |

### 原型24的参数

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `Index` | 目标成员下标，编译期常量；0取first，1取second。 |
| `T1` | pair第一成员（first）的类型。 |
| `T2` | pair第二成员（second）的类型。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入/输出 | 待按下标访问的pair对象；Index为0取first、为1取second。 |

### 原型25的参数

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `Index` | 目标元素下标，编译期常量；须满足Index < Size。 |
| `T` | 数组元素类型。 |
| `Size` | 数组长度，编译期常量。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入/输出 | 待按下标访问的数组对象；返回第Index个元素的右值引用，可被移动。 |

### 原型26的参数

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `Index` | 目标元素下标，编译期常量；须满足Index < Size。 |
| `T` | 数组元素类型。 |
| `Size` | 数组长度，编译期常量。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入/输出 | 待按下标访问的数组对象；返回第Index个元素的引用。 |

### 原型27的参数

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `Index` | 目标元素下标，编译期常量；须满足Index < Size。 |
| `T` | 数组元素类型。 |
| `Size` | 数组长度，编译期常量。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入 | 待按下标访问的只读数组对象；返回第Index个元素的常量右值引用。 |

### 原型28的参数

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `Index` | 目标元素下标，编译期常量；须满足Index < Size。 |
| `T` | 数组元素类型。 |
| `Size` | 数组长度，编译期常量。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入 | 待按下标访问的只读数组对象；返回第Index个元素的常量引用。 |

### 原型29的参数

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `Index` | 目标alternative的编译期索引，须小于Types的数量。 |
| `Types` | variant所有候选类型，按声明顺序排列。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入 | 当前必须持有所选alternative的variant对象；返回引用依赖其存储的有效期。 |

### 原型30的参数

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `Index` | 目标alternative的编译期索引，须小于Types的数量。 |
| `Types` | variant所有候选类型，按声明顺序排列。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入 | 当前必须持有所选alternative的只读variant对象；返回引用依赖其存储的有效期。 |

### 原型31的参数

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `Index` | 目标alternative的编译期索引，须小于Types的数量。 |
| `Types` | variant所有候选类型，按声明顺序排列。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入 | 当前必须持有所选alternative的variant对象；返回引用依赖其存储的有效期。 |

### 原型32的参数

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `Index` | 目标alternative的编译期索引，须小于Types的数量。 |
| `Types` | variant所有候选类型，按声明顺序排列。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入 | 当前必须持有所选alternative的只读variant对象；返回引用依赖其存储的有效期。 |

### 原型33的参数

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `T` | 须在Types中恰好出现一次的目标alternative类型。 |
| `Types` | variant所有候选类型，按声明顺序排列。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入 | 当前必须持有所选alternative的variant对象；返回引用依赖其存储的有效期。 |

### 原型34的参数

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `T` | 须在Types中恰好出现一次的目标alternative类型。 |
| `Types` | variant所有候选类型，按声明顺序排列。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入 | 当前必须持有所选alternative的只读variant对象；返回引用依赖其存储的有效期。 |

### 原型35的参数

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `T` | 须在Types中恰好出现一次的目标alternative类型。 |
| `Types` | variant所有候选类型，按声明顺序排列。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入 | 当前必须持有所选alternative的variant对象；返回引用依赖其存储的有效期。 |

### 原型36的参数

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `T` | 须在Types中恰好出现一次的目标alternative类型。 |
| `Types` | variant所有候选类型，按声明顺序排列。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入 | 当前必须持有所选alternative的只读variant对象；返回引用依赖其存储的有效期。 |

## 返回值说明

| 适用原型 | 返回值类型 | 含义 |
| --- | --- | --- |
| 原型1 | `T1 &&` | 返回对象引用；被引用对象须在引用使用期间保持有效。 |
| 原型2 | `T1 &` | 返回对象引用；被引用对象须在引用使用期间保持有效。 |
| 原型3 | `const T1 &&` | 返回对象引用；被引用对象须在引用使用期间保持有效。 |
| 原型4 | `const T1 &` | 返回对象引用；被引用对象须在引用使用期间保持有效。 |
| 原型5 | `T1 &&` | 返回对象引用；被引用对象须在引用使用期间保持有效。 |
| 原型6 | `T1 &&` | 返回对象引用；被引用对象须在引用使用期间保持有效。 |
| 原型7 | `T1 &` | 返回对象引用；被引用对象须在引用使用期间保持有效。 |
| 原型8 | `T1 &` | 返回对象引用；被引用对象须在引用使用期间保持有效。 |
| 原型9 | `const T1 &&` | 返回对象引用；被引用对象须在引用使用期间保持有效。 |
| 原型10 | `const T1 &&` | 返回对象引用；被引用对象须在引用使用期间保持有效。 |
| 原型11 | `const T1 &` | 返回对象引用；被引用对象须在引用使用期间保持有效。 |
| 原型12 | `const T1 &` | 返回对象引用；被引用对象须在引用使用期间保持有效。 |
| 原型13 | `T &&` | 返回对象引用；被引用对象须在引用使用期间保持有效。 |
| 原型14 | `T &` | 返回对象引用；被引用对象须在引用使用期间保持有效。 |
| 原型15 | `const T &&` | 返回对象引用；被引用对象须在引用使用期间保持有效。 |
| 原型16 | `const T &` | 返回对象引用；被引用对象须在引用使用期间保持有效。 |
| 原型17 | `const tuple_element_t<Index, tuple<T...>> &&` | 返回对象引用；被引用对象须在引用使用期间保持有效。 |
| 原型18 | `const tuple_element_t<Index, tuple<T...>> &` | 返回对象引用；被引用对象须在引用使用期间保持有效。 |
| 原型19 | `tuple_element_t<Index, tuple<T...>> &&` | 返回对象引用；被引用对象须在引用使用期间保持有效。 |
| 原型20 | `tuple_element_t<Index, tuple<T...>> &` | 返回对象引用；被引用对象须在引用使用期间保持有效。 |
| 原型21 | `const tuple_element_t<Index, pair<T1, T2>> &&` | 返回对象引用；被引用对象须在引用使用期间保持有效。 |
| 原型22 | `const tuple_element_t<Index, pair<T1, T2>> &` | 返回对象引用；被引用对象须在引用使用期间保持有效。 |
| 原型23 | `tuple_element_t<Index, pair<T1, T2>> &&` | 返回对象引用；被引用对象须在引用使用期间保持有效。 |
| 原型24 | `tuple_element_t<Index, pair<T1, T2>> &` | 返回对象引用；被引用对象须在引用使用期间保持有效。 |
| 原型25 | `T &&` | 返回对象引用；被引用对象须在引用使用期间保持有效。 |
| 原型26 | `T &` | 返回对象引用；被引用对象须在引用使用期间保持有效。 |
| 原型27 | `const T &&` | 返回对象引用；被引用对象须在引用使用期间保持有效。 |
| 原型28 | `const T &` | 返回对象引用；被引用对象须在引用使用期间保持有效。 |
| 原型29 | `variant_alternative_t<Index, variant<Types...>>&`（由decltype(auto)推导） | 返回当前活跃候选的对应引用；活动索引不匹配时触发trap，不抛出bad_variant_access。 |
| 原型30 | `const variant_alternative_t<Index, variant<Types...>>&`（由decltype(auto)推导） | 返回当前活跃候选的对应引用；活动索引不匹配时触发trap，不抛出bad_variant_access。 |
| 原型31 | `variant_alternative_t<Index, variant<Types...>>&&`（由decltype(auto)推导） | 返回当前活跃候选的对应引用；活动索引不匹配时触发trap，不抛出bad_variant_access。 |
| 原型32 | `const variant_alternative_t<Index, variant<Types...>>&&`（由decltype(auto)推导） | 返回当前活跃候选的对应引用；活动索引不匹配时触发trap，不抛出bad_variant_access。 |
| 原型33 | `T&`（由decltype(auto)推导） | 返回当前活跃候选的对应引用；活动索引不匹配时触发trap，不抛出bad_variant_access。 |
| 原型34 | `const T&`（由decltype(auto)推导） | 返回当前活跃候选的对应引用；活动索引不匹配时触发trap，不抛出bad_variant_access。 |
| 原型35 | `T&&`（由decltype(auto)推导） | 返回当前活跃候选的对应引用；活动索引不匹配时触发trap，不抛出bad_variant_access。 |
| 原型36 | `const T&&`（由decltype(auto)推导） | 返回当前活跃候选的对应引用；活动索引不匹配时触发trap，不抛出bad_variant_access。 |

## 约束说明

- 按索引访问时，`Index`须小于对应对象的元素数量；空array和空tuple没有可访问的元素。pair和complex的有效索引为0、1。
- 按类型访问tuple时，目标类型须至少出现一次；当前实现遇到重复类型时选择第一次出现的位置，这与标准库要求类型唯一的规则不同。按类型访问pair时，目标类型须恰好出现一次，以避免重载歧义。
- 返回引用保留对应原型的const限定和值类别；元素类型本身为引用时，最终类型还遵循引用折叠规则。
- 返回右值引用本身不移动元素；是否移动由调用方对返回引用的后续使用决定。
- 返回引用不延长源对象的生命周期；必须在源对象仍有效时使用，不能返回指向局部对象元素的引用。
- 须包含各原型标注的公开头文件；complex对象自身仍受当前`complex<float>`支持范围限制。
- 原型1—28声明`noexcept`；variant的8个重载没有`noexcept`声明。元素访问不执行元素构造、赋值或比较。

- variant按索引访问要求Index有效且所选类型非void；按类型访问要求目标类型恰好出现一次。当前持有的索引必须匹配，否则实现直接trap；这与标准库抛出bad_variant_access的失败路径不同。需要处理不匹配时可先用holds_alternative或get_if检查。

## 调用示例

### SIMD 编程

把 2 × 2 分块网格转置。每个核按输出编号先算出二维坐标，再用编译期下标 get<1>、get<0> 交换行列，得到源块编号。输出取自输入块 0、2、1、3。

每个块有 8 个连续的 `unsigned`。输入和输出是独立的 32 字节对齐缓冲区，每个输出块启动一个核。搬入完成后才由 MTE3 写回该块。

```cpp
#include <asc/std/array>
#include "c_api/asc_simd.h"

__global__ __vector__ void transpose_tile_grid(__gm__ unsigned* input, __gm__ unsigned* output)
{
    asc_init();
    constexpr unsigned tile_size = 8;
    const unsigned tile = block_idx;
    const asc::std::array<unsigned, 2> position{{tile / 2, tile % 2}};
    const unsigned source = asc::std::get<1>(position) * 2 + asc::std::get<0>(position);
    __ubuf__ unsigned local[tile_size];
    asc_copy_gm2ub(local, input + source * tile_size, sizeof(local));
    asc_sync_notify(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_MTE2, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + tile * tile_size, local, sizeof(local));
    asc_sync();
}
```

### SIMT 编程

每个线程读取一个框的两个横坐标，得到非负宽度。通过 get<1> 的可写左值引用将右边界夹到左边界，通过转发函数读取端点。左值、右值以及它们的 const 形式都保留元素限定；这里按值读出坐标。端点 (3, 8)、(7, 5) 得到 [5, 0]。

按一维网格启动至少 `count` 个线程，输入和输出使用独立缓冲区。

```cpp
#include <asc/std/array>
#include <asc/std/utility>

template <unsigned Index, class Bounds>
CANN_ASC_STL_API unsigned endpoint(Bounds&& box)
{
    return asc::std::get<Index>(asc::std::forward<Bounds>(box));
}

__global__ void box_width(const unsigned* input, unsigned* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    asc::std::array<unsigned, 2> bounds{{input[2 * i], input[2 * i + 1]}};
    const auto& read = bounds;
    if (endpoint<1>(read) < endpoint<0>(read)) {
        asc::std::get<1>(bounds) = endpoint<0>(read);
    }
    output[i] = endpoint<1>(asc::std::move(bounds)) - endpoint<0>(read);
}
```

同一数组的四种实参可以交给上例的转发函数。直接调用时，设 `a` 为 `asc::std::array<unsigned, 2>`，`ca` 为它的只读引用。

| 调用 | 返回类型 |
| --- | --- |
| `asc::std::get<0>(a)` | `unsigned&` |
| `asc::std::get<0>(ca)` | `const unsigned&` |
| `asc::std::get<0>(asc::std::move(a))` | `unsigned&&` |
| `asc::std::get<0>(asc::std::move(ca))` | `const unsigned&&` |

其他对象类型的重载按下表选择。应包含该对象类型对应的头文件。

| 对象 | 调用举例 | 读取内容 |
| --- | --- | --- |
| `asc::std::tuple<unsigned, short> tile` | `asc::std::get<0>(tile)`、`asc::std::get<short>(tile)` | 第一项或唯一的 `short` 项。 |
| `asc::std::pair<unsigned, short> tile` | `asc::std::get<1>(tile)`、`asc::std::get<unsigned>(tile)`、`asc::std::get<short>(tile)` | 第二项、按类型选择的第一项或第二项。 |
| `asc::std::variant<unsigned, short> value` | `asc::std::get<1>(value)`、`asc::std::get<short>(value)` | 当前活动项须为 `short`。 |
| `asc::std::complex<float> z` | `asc::std::get<0>(z)`、`asc::std::get<1>(z)` | 实部和虚部。 |
| `asc::std::integer_sequence<int, 4, 8> strides` | `asc::std::get<1>(strides)` | 编译期常量 8，按值返回。 |
| `asc::std::ranges::subrange<int*> tile` | `asc::std::get<0>(tile)`、`asc::std::get<1>(tile)` | 起点和终点，按值返回。 |

## 关联API

- [本头文件的接口列表](asc_std_array.md)
