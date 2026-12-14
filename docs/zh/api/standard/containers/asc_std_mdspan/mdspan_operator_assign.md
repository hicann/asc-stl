# asc::std::mdspan::`operator=`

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

头文件路径为：`<asc/std/mdspan>`。

`asc::std::mdspan::operator=`按所选赋值重载更新对象，并返回规定的结果。

标准语义参考：[cppreference `mdspan`](https://en.cppreference.com/w/cpp/header/mdspan)。

## 函数原型

所属类型：[`asc::std::mdspan`](mdspan.md)。

### 原型1

```cpp
// asc::std::mdspan 类内的声明节选；模板形参和其他成员由所属类提供。
constexpr mdspan<Element, Extents, Layout, Accessor>& operator=(const mdspan<Element, Extents, Layout, Accessor>& other);
```

### 原型2

```cpp
// asc::std::mdspan 类内的声明节选；模板形参和其他成员由所属类提供。
constexpr mdspan<Element, Extents, Layout, Accessor>& operator=(mdspan<Element, Extents, Layout, Accessor>&& other);
```

## 参数说明

### 原型1的参数

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `other` | 输入 | 赋值来源对象；左值形式复制其状态，右值形式按对应成员的移动操作转移状态。 |

### 原型2的参数

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `other` | 输入/输出 | 赋值来源对象；左值形式复制其状态，右值形式按对应成员的移动操作转移状态。 |

## 返回值说明

| 适用原型 | 返回值类型 | 含义 |
| --- | --- | --- |
| 原型1 | `mdspan<Element, Extents, Layout, Accessor> &` | 返回更新后的当前对象引用，可继续进行赋值或复合操作。 |
| 原型2 | `mdspan<Element, Extents, Layout, Accessor> &` | 返回更新后的当前对象引用，可继续进行赋值或复合操作。 |

## 约束说明

- C++17起可使用一维`operator[]`；多参数`operator[]`按编译器的C++23多维下标特性开放。
- Host、AI Core SIMD编程 和AI Core SIMT编程兼容plain pointer域。

## 调用示例

每个线程处理一个分块。每个分块为 2×3，物理行跨度为 4 个 int，末尾的 99 或 88 是填充，不能进入计算。依次复制和移动视图元数据，把同一片存储交给调度阶段取末列和。 输入 [1,2,3,99,4,5,6,99], [10,20,30,88,40,50,60,88] 时输出 [9, 90]。

```cpp
#include <asc/std/mdspan>
#include <asc/std/cstddef>
#include <asc/std/array>
#include <asc/std/utility>

__global__ void tensor_mdspan_operator_assign(const int* input, int* output, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    using Shape = asc::std::extents<int, 2, 3>;
    using View = asc::std::mdspan<const int, Shape, asc::std::layout_stride>;
    const asc::std::array<int, 2> strides{{4, 1}};
    const View::mapping_type pitch(Shape{}, strides);
    View tile(input + 8 * row, pitch);
    View cursor(tile);
    cursor = tile;
    View dispatch(tile);
    dispatch = static_cast<View&&>(cursor);
    output[row] = dispatch(0, 2) + dispatch(1, 2);
}
```

## 关联API

- [`asc::std::mdspan`](mdspan.md)
- [本头文件的接口列表](asc_std_mdspan.md)
