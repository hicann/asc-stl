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

`tuple` 和 `pair` 可按索引或唯一类型取元素；`complex<float>` 可按索引取实部或虚部。`variant` 的索引或类型必须与当前保存的值匹配，匹配失败会触发 trap。需要先判断时使用 `get_if`。整数序列按值返回常量，子范围按值返回起点或终点。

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
| `T1` | 按类型访问的目标元素类型；须在tuple的元素类型中恰好出现一次。 |
| `Args` | tuple各元素的类型列表。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入/输出 | 待按类型访问的tuple对象；返回其中类型为T1的元素的右值引用，可被移动。 |

### 原型2的参数

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `T1` | 按类型访问的目标元素类型；须在tuple的元素类型中恰好出现一次。 |
| `Args` | tuple各元素的类型列表。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入/输出 | 待按类型访问的tuple对象；返回其中类型为T1的元素的引用。 |

### 原型3的参数

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `T1` | 按类型访问的目标元素类型；须在tuple的元素类型中恰好出现一次。 |
| `Args` | tuple各元素的类型列表。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入 | 待按类型访问的只读tuple对象；返回其中类型为T1的元素的常量右值引用。 |

### 原型4的参数

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `T1` | 按类型访问的目标元素类型；须在tuple的元素类型中恰好出现一次。 |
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

`out` 指向可容纳 41 个 `int` 的全局内存。每四项选同一元素，依次传入可写左值、常量左值、可写右值、常量右值。用编译期下标读取数组末项、元组、pair、复数虚部和 variant 的活动成员。按类型选取时，short 在元组及 variant 中唯一，int 和 short 分别选中 pair 的首、次项。这里读取引用，没有搬走元素。最后五项另取整数序列的第二个常量及 subrange 的两个端点。终点指向数组之后，只计算距离。预期写入 `[7, 7, 7, 7, 2, 2, 2, 2, 11, 11, 11, 11, 13, 13, 13, 13, 13, 13, 13, 13, 17, 17, 17, 17, 23, 23, 23, 23, 29, 29, 29, 29, 29, 29, 29, 29, -6, 31, 2, 31, 2]`。

```cpp
#include <asc/std/array>
#include <asc/std/tuple>
#include <asc/std/utility>
#include <asc/std/complex>
#include <asc/std/variant>
#include <asc/std/type_traits>
#include <asc/std/ranges>

namespace s = asc::std;

template<asc::std::size_t I, class T>
CANN_ASC_STL_API void read_index(T& value, __gm__ int* out)
{
    const T& cv = value;
    using E = s::remove_reference_t<decltype(s::get<I>(value))>;
    static_assert(s::is_same_v<decltype(s::get<I>(cv)), const E&>);
    static_assert(s::is_same_v<decltype(s::get<I>(s::move(value))), E&&>);
    static_assert(s::is_same_v<decltype(s::get<I>(s::move(cv))), const E&&>);
    out[0] = static_cast<int>(s::get<I>(value));
    out[1] = static_cast<int>(s::get<I>(cv));
    out[2] = static_cast<int>(s::get<I>(s::move(value)));
    out[3] = static_cast<int>(s::get<I>(s::move(cv)));
}

template<class I, class T>
CANN_ASC_STL_API void read_type(T& value, __gm__ int* out)
{
    const T& cv = value;
    using E = s::remove_reference_t<decltype(s::get<I>(value))>;
    static_assert(s::is_same_v<decltype(s::get<I>(cv)), const E&>);
    static_assert(s::is_same_v<decltype(s::get<I>(s::move(value))), E&&>);
    static_assert(s::is_same_v<decltype(s::get<I>(s::move(cv))), const E&&>);
    out[0] = static_cast<int>(s::get<I>(value));
    out[1] = static_cast<int>(s::get<I>(cv));
    out[2] = static_cast<int>(s::get<I>(s::move(value)));
    out[3] = static_cast<int>(s::get<I>(s::move(cv)));
}

extern "C" __global__ __vector__ void example_array_get(__gm__ int* out)
{
    s::array<int, 2> a{{3, 7}};
    s::tuple<int, short> t{2, static_cast<short>(11)};
    s::pair<int, short> p{13, static_cast<short>(17)};
    s::complex<float> z{19.0F, 23.0F};
    s::variant<int, short> v(s::in_place_index<1>, static_cast<short>(29));
    read_index<1>(a, out);
    read_index<0>(t, out + 4);
    read_type<short>(t, out + 8);
    read_index<0>(p, out + 12);
    read_type<int>(p, out + 16);
    read_type<short>(p, out + 20);
    read_index<1>(z, out + 24);
    read_index<1>(v, out + 28);
    read_type<short>(v, out + 32);
    s::integer_sequence<int, 4, -6, 8> seq;
    out[36] = s::get<1>(seq);
    int raw[] = {31, 37};
    const s::ranges::subrange<int*> bounds(raw + 0, raw + 2);
    out[37] = *s::get<0>(bounds);
    out[38] = s::get<1>(bounds) - raw;
    out[39] = *s::get<0>(s::ranges::subrange<int*>(raw + 0, raw + 2));
    out[40] = s::get<1>(s::ranges::subrange<int*>(raw + 0, raw + 2)) - raw;
}
```

## 关联API

- [本头文件的接口列表](asc_std_array.md)
