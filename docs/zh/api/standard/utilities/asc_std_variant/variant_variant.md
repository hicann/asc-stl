# asc::std::variant::variant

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

头文件路径为：`<asc/std/variant>`。

`asc::std::variant::variant`按本页所列构造形态初始化`variant`对象。

标准语义参考：[cppreference `variant`](https://en.cppreference.com/w/cpp/header/variant)。

## 函数原型

所属类型：[`asc::std::variant<Types...>`](variant.md)。以下为类内声明；未命名约束形参和默认索引用于选择重载，调用方无需指定。

### 默认构造

```cpp
template <class First = variant_alternative_t<0, variant>, enable_if_t<is_default_constructible_v<First>, int> = 0>
constexpr variant() noexcept(is_nothrow_default_constructible_v<First>);
```

### 复制构造

```cpp
constexpr variant(const variant& other);
```

### 移动构造

```cpp
constexpr variant(variant&& other);
```

### 值转换构造

```cpp
template <class T, size_t Index = __variant_best_match<remove_cvref_t<T>, void, Types...>::value,
    enable_if_t<Index != variant_npos && is_constructible_v<variant_alternative_t<Index, variant>, T>, int> = 0>
constexpr variant(T&& value) noexcept(
    is_nothrow_constructible_v<variant_alternative_t<Index, variant>, T>);
```

### 按索引原位构造

```cpp
template <size_t Index, class... Args, enable_if_t<(Index < sizeof...(Types)), int> = 0>
constexpr explicit variant(in_place_index_t<Index>, Args&&... args) noexcept(
    is_nothrow_constructible_v<variant_alternative_t<Index, variant>, Args...>);
```

### 按类型原位构造

```cpp
template <class T, class... Args, size_t Index = __variant_index_v<T, Types...>,
    enable_if_t<Index != variant_npos && __variant_type_count_v<T, Types...> == 1, int> = 0>
constexpr explicit variant(in_place_type_t<T>, Args&&... args) noexcept(
    is_nothrow_constructible_v<T, Args...>);
```

### Host按索引使用初始化列表

```cpp
template <size_t Index, class Up, class... Args,
    enable_if_t<(Index < sizeof...(Types)) &&
            is_constructible_v<variant_alternative_t<Index, variant>, ::std::initializer_list<Up>&, Args...>,
        int> = 0>
constexpr explicit variant(in_place_index_t<Index>, ::std::initializer_list<Up> list,
    Args&&... args) noexcept(is_nothrow_constructible_v<variant_alternative_t<Index, variant>,
    ::std::initializer_list<Up>&, Args...>);
```

### Host按类型使用初始化列表

```cpp
template <class T, class Up, class... Args, size_t Index = __variant_index_v<T, Types...>,
    enable_if_t<Index != variant_npos && __variant_type_count_v<T, Types...> == 1 &&
            is_constructible_v<T, ::std::initializer_list<Up>&, Args...>,
        int> = 0>
constexpr explicit variant(in_place_type_t<T>, ::std::initializer_list<Up> list,
    Args&&... args) noexcept(is_nothrow_constructible_v<T, ::std::initializer_list<Up>&, Args...>);
```

## 参数说明

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `Types` | 所属`variant`的备选类型列表，不得包含数组、引用或`void`。 |
| `T` | 按类型原位构造时选择的备选类型，须恰好出现一次。 |
| `Index` | 按索引构造时的备选位置，从0起且小于备选类型数量；按类型或值选择的形式由实现推导。 |
| `Args` | 转发给所选备选类型构造函数的参数类型。 |
| `Up` | Host初始化列表的元素类型。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `other` | 输入；交换时为输入/输出 | 同类型来源对象；右值形式允许移动其活动备选值，交换会改变两个对象。 |
| `value` | 输入（可能被移动） | 用于选择并构造或赋值活动备选项的值。 |
| `args` | 输入（可能被移动） | 转发给所选类型构造函数的实参。 |
| `list` | 输入 | 仅Host形式提供的初始化列表；与其余实参一起用于构造。 |

## 返回值说明

无返回值。

## 约束说明

- 对象一次保存一个活动备选值，读取前须通过`index()`确认所选备选项。
- Device使用的备选类型及构造、赋值、析构和交换操作须在对应编程模式可用且不抛出异常。
- 按索引形式要求索引在范围内；按类型形式要求该类型在备选列表中恰好出现一次。所选类型必须能由给定实参构造。
- 带`::std::initializer_list`的重载仅可在Host调用。
- 默认构造要求首个备选类型可默认构造，并激活索引0。值转换构造要求存在可选择且可构造的备选类型。

## 调用示例

### SIMT · 按分支索引构造量化参数

显式选择有符号零点或无符号尺度分支，构造后按索引写回。 一维网格每线程处理一条。输入 `[[0,-2],[1,8]]` 得到 `[[-2],[8]]`。

```cpp
#include <asc/std/variant>
#include <asc/std/cstddef>

__global__ void tile_variant_variant(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int* row = input + 2 * i;
    using Parameter = asc::std::variant<int, unsigned>;
    const Parameter parameter = row[0] == 0 ? Parameter(asc::std::in_place_index<0>, row[1])
        : Parameter(asc::std::in_place_index<1>, static_cast<unsigned>(row[1]));
    output[i] = parameter.index() == 0 ? asc::std::get<0>(parameter) : static_cast<int>(asc::std::get<1>(parameter));
}
```

## 关联API

- [本头文件的接口列表](asc_std_variant.md)
