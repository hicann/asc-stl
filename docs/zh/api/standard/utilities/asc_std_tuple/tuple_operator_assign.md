# asc::std::tuple::`operator=`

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

头文件路径为：`<asc/std/tuple>`。

`asc::std::tuple::operator=`按所选赋值重载更新对象，并返回规定的结果。

标准语义参考：[cppreference `tuple`](https://en.cppreference.com/w/cpp/header/tuple)。

## 函数原型

所属类型：[`asc::std::tuple`](tuple.md)。

### 原型1

```cpp
// asc::std::tuple 类内的声明节选；模板形参和其他成员由所属类提供。
tuple<Types...>& operator=(const tuple<Types...>& other);
```

### 原型2

```cpp
// asc::std::tuple 类内的声明节选；模板形参和其他成员由所属类提供。
tuple<Types...>& operator=(tuple<Types...>&& other);
```

### 原型3

```cpp
// asc::std::tuple 类内的声明节选；模板形参和其他成员由所属类提供。
template<class... Other, enable_if_t<sizeof...(Other) == sizeof...(Types), int> = 0> tuple<Types...>& operator=(const tuple<Other...>& other);
```

### 原型4

```cpp
// asc::std::tuple 类内的声明节选；模板形参和其他成员由所属类提供。
template<class... Other, enable_if_t<sizeof...(Other) == sizeof...(Types), int> = 0> tuple<Types...>& operator=(tuple<Other...>&& other);
```

## 参数说明

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `Other` | 原型3、4的逐元素赋值来源tuple的元素类型包，元素数须与`Types...`相同。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `other` | 输入 | 赋值来源tuple：原型1、3为左值引用逐元素拷贝赋值，原型2、4为右值引用逐元素移动赋值。 |

## 返回值说明

| 适用原型 | 返回值类型 | 含义 |
| --- | --- | --- |
| 原型1-4 | `tuple<Types...>&` | 返回赋值后的自身引用。 |

## 约束说明

- 工具本身不额外分配容器存储；元素构造、赋值、交换或传入可调用体仍可按其自身语义分配或抛出，不能据此保证整个调用不分配。

## 调用示例

### SIMT · 覆盖预设的采样区间

将已解码的描述符赋给当前区间，输出长度。 一维网格每线程处理一条。输入 `[[2,8],[4,4]]` 得到 `[[6],[0]]`。

```cpp
#include <asc/std/tuple>
#include <asc/std/cstddef>

__global__ void tile_tuple_operator_assign(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int* row = input + 2 * i;
    asc::std::tuple<int, int> current{};
    const asc::std::tuple<int, int> decoded(row[0], row[1]);
    current = decoded;
    output[i] = asc::std::get<1>(current) - asc::std::get<0>(current);
}
```

## 关联API

- [`asc::std::tuple`](tuple.md)
- [本头文件的接口列表](asc_std_tuple.md)
