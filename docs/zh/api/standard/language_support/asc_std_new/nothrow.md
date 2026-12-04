# asc::std::nothrow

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

头文件路径为：`<asc/std/new>`。

该常量可作为函数参数，标识调用方约定的失败处理方式。具体行为由接收标签的函数实现。

标准语义参考：[cppreference `new`](https://en.cppreference.com/w/cpp/header/new)。

## 声明

```cpp
namespace asc::std {
inline constexpr nothrow_t nothrow{};
} // namespace asc::std
```

## 约束说明

- 该类型与编译器或宿主标准库的同名类型不同。本头文件没有接收此标签的动态分配重载。

## 调用示例

`out` 指向可容纳 3 个 `int` 的全局内存。常量对象 nothrow 的类型是 const nothrow_t。示例的查找函数以该标签选择“失败返回空指针”的调用形式。已有的两个槽位中，下标 1 存放 9，下标 2 和 −1 越界。该函数只查询已有存储。预期写入 `[9, 1, 1]`。

```cpp
#include <asc/std/new>
#include <asc/std/type_traits>

namespace s = asc::std;

CANN_ASC_STL_API int* find_slot(int* base, int count, int index, s::nothrow_t) noexcept
{
    return index >= 0 && index < count ? base + index : nullptr;
}

extern "C" __global__ __vector__ void example_new_nothrow(__gm__ int* out)
{
    static_assert(s::is_same_v<decltype(s::nothrow), const s::nothrow_t>);
    int data[] = {4, 9};
    int* found = find_slot(data, 2, 1, s::nothrow);
    out[0] = *found;
    out[1] = find_slot(data, 2, 2, s::nothrow) == nullptr;
    out[2] = find_slot(data, 2, -1, s::nothrow) == nullptr;
}
```

## 关联API

- [本头文件的接口列表](asc_std_new.md)
