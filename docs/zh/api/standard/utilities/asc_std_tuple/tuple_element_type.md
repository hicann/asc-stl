# asc::std::tuple_element::type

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

头文件路径为：`<asc/std/tuple>`、`<asc/std/utility>`。

`tuple_element<Index, T>::type`标识受支持类tuple对象中指定索引处的元素类型。

标准语义参考：[cppreference `tuple`](https://en.cppreference.com/w/cpp/header/tuple)。

## 声明

### 原型1

```cpp
// asc::std::tuple_element 类内的声明节选；模板形参和其他成员由所属类提供。
using type = T;
```

此原型对应头文件：`<asc/std/tuple>`、`<asc/std/utility>`。

### 原型2

```cpp
// asc::std::tuple_element 类内的声明节选；模板形参和其他成员由所属类提供。
using type = const tuple_element_t<Index, T>;
```

此原型对应头文件：`<asc/std/tuple>`、`<asc/std/utility>`。

### 原型3

```cpp
// asc::std::tuple_element 类内的声明节选；模板形参和其他成员由所属类提供。
using type = const volatile tuple_element_t<Index, T>;
```

此原型对应头文件：`<asc/std/tuple>`、`<asc/std/utility>`。

### 原型4

```cpp
// asc::std::tuple_element 类内的声明节选；模板形参和其他成员由所属类提供。
using type = volatile tuple_element_t<Index, T>;
```

此原型对应头文件：`<asc/std/tuple>`、`<asc/std/utility>`。

## 约束说明

- 这是编译期类型或大小查询；类型须满足对应tuple-like特征，索引须在元素范围内。

## 调用示例

### SIMT · 按声明的字段类型组装描述符

读出第二个字段的类型，用它保存非负步长，再与行号相乘。 一维网格每线程处理一条。输入 `[[2,8],[4,3]]` 得到 `[[16],[12]]`。

```cpp
#include <asc/std/tuple>
#include <asc/std/cstddef>

__global__ void tile_tuple_element_type(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int* row = input + 2 * i;
    using Fields = asc::std::tuple<int, unsigned>;
    const asc::std::tuple_element<1, Fields>::type stride = static_cast<unsigned>(row[1]);
    output[i] = static_cast<int>(row[0] * stride);
}
```

## 关联API

- [本头文件的接口列表](asc_std_tuple.md)
