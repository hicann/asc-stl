# asc::std::nothrow_t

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

该标签类型可作为函数参数，标识调用方约定的失败处理方式。具体行为由接收标签的函数实现。

标准语义参考：[cppreference `new`](https://en.cppreference.com/w/cpp/header/new)。

## 声明

```cpp
namespace asc::std {
struct nothrow_t {
    explicit nothrow_t() = default;
};
} // namespace asc::std
```

## 约束说明

- 该类型与编译器或宿主标准库的同名类型不同。本头文件没有接收此标签的动态分配重载。

## 调用示例

`out` 指向可容纳 4 个 `int` 的全局内存。nothrow_t 是可显式默认构造的空标签，不能由 int 构造。命名标签及临时标签可传给同一辅助函数；唯一的有效下标 0 读到 7，下标 1 返回空指针。预期写入 `[1, 0, 7, 1]`。

```cpp
#include <asc/std/new>
#include <asc/std/type_traits>

namespace s = asc::std;

CANN_ASC_STL_API int* find_slot(int* base, int count, int index, s::nothrow_t) noexcept
{
    return index >= 0 && index < count ? base + index : nullptr;
}

extern "C" __global__ __vector__ void example_new_nothrow_t(__gm__ int* out)
{
    s::nothrow_t tag{};
    int data[] = {7};
    out[0] = s::is_empty_v<s::nothrow_t>;
    out[1] = s::is_constructible_v<s::nothrow_t, int>;
    out[2] = *find_slot(data, 1, 0, tag);
    out[3] = find_slot(data, 1, 1, s::nothrow_t{}) == nullptr;
}
```

以下是预期被拒绝的 Kernel。当前头文件提供的全局 placement new 重载要求第二个参数是 void*；它未提供接受 asc::std::nothrow_t 的动态分配重载。

```cpp
#include <asc/std/new>
#include <asc/std/type_traits>

namespace s = asc::std;

extern "C" __global__ __vector__ void rejected_example_new_nothrow_t(__gm__ int* out)
{
    void* ptr = ::operator new(sizeof(int), s::nothrow);
    out[0] = ptr != nullptr;
}
```

## 关联API

- [本头文件的接口列表](asc_std_new.md)
