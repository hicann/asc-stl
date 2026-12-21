# asc::std::move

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

头文件路径为：`<asc/std/algorithm>`、`<asc/std/utility>`。

`asc::std::move`的一参数形式把对象转换为保留原类型限定的右值引用；三参数形式把输入范围的元素按顺序移动到输出范围。

标准语义参考：[cppreference `algorithm`](https://en.cppreference.com/w/cpp/header/algorithm)。

## 函数原型

### 原型1

```cpp
namespace asc::std {
template<class T> [[nodiscard]] constexpr asc::std::remove_reference_t<T>&& move(T&& value) noexcept;
} // namespace asc::std
```

此原型对应头文件：`<asc/std/utility>`。

### 原型2

```cpp
namespace asc::std {
template<class InputIterator, class OutputIterator> constexpr OutputIterator move(InputIterator first, InputIterator last, OutputIterator result);
} // namespace asc::std
```

此原型对应头文件：`<asc/std/algorithm>`。

## 参数说明

### 原型1的参数

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `T` | 待进行值类别转换的对象类型。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入/输出 | 待转换为右值引用的对象；返回引用不延长对象生命周期。 |

### 原型2的参数

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `InputIterator` | 读取输入范围元素的迭代器类型。 |
| `OutputIterator` | 写入目标范围的迭代器类型。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `first` | 输入 | 输入范围的起始迭代器。 |
| `last` | 输入 | 输入范围的结束迭代器，不包含该位置。 |
| `result` | 输出 | 输出范围的起始迭代器；目标存储须有足够容量。 |

## 返回值说明

| 适用原型 | 返回值类型 | 含义 |
| --- | --- | --- |
| 原型1 | `asc::std::remove_reference_t<T>&&` | 返回引用同一对象的右值引用；该引用不延长原对象生命周期。 |
| 原型2 | `OutputIterator` | 返回输出范围中最后一个写入元素之后的位置。 |

## 约束说明

- 返回与输出参数同类型的迭代器，保留计数等适配器状态。连续指针优化路径开启库断言时检查输入距离非负。调用方须保证输出容量足够。
- 一参数形式只进行值类别转换，返回引用不延长原对象生命周期。
- 三参数形式要求[first, last)是有效范围、输出范围容量充足，且源与目标不得以违反标准前置条件的方式重叠。

## 调用示例

### SIMT · 转移已暂存的采样行

使用范围重载将线程局部记录转移到本行的输出区域。一维网格每线程处理一行。输入行 `[9, 2, 6, 1], [0, 3, 0, 4]` 的结果为 `[9, 2, 6, 1], [0, 3, 0, 4]`。

```cpp
#include <asc/std/algorithm>
#include <asc/std/cstddef>

__global__ void stage_move(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int* row = input + 4 * i;
    int* dest = output + 4 * i;
    int staged[4] = {row[0], row[1], row[2], row[3]};
    asc::std::move(staged, staged + 4, dest);
}
```

## 关联API

- [本头文件的接口列表](asc_std_algorithm.md)
