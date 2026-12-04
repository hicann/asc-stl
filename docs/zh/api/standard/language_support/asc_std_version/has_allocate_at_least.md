# CANN_ASC_STL_HAS_ALLOCATE_AT_LEAST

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

包含 `<asc/std/version>` 后，检查 `CANN_ASC_STL_HAS_ALLOCATE_AT_LEAST` 可以判断当前配置能否通过分配器请求至少指定数量的元素。

## 声明

这是一个无参数的整型宏。从 C++17 起可在 `#if` 中直接写宏名。

## 约束说明

本版本在 C++17 和 C++20 下均将该宏定义为 1。

## 调用示例

`out` 指向全局内存，可写入 2 个 `int`。此宏取 1，可使用分配器适配函数。LocalAllocator 从调用者预留的 3 个 int 中借出空间，只提供 allocate(size_t)。请求 2 个元素时，库调用它并返回原指针和请求数量 2。预期写入 `[1, 2]`。

```cpp
#include <asc/std/version>
#include <asc/std/memory>

namespace s = asc::std;

struct LocalAllocator {
    using value_type = int;
    int* storage;
    CANN_ASC_STL_API int* allocate(s::size_t) { return storage; }
};

extern "C" __global__ __vector__ void example_version_has_allocate_at_least(__gm__ int* out)
{
    #if CANN_ASC_STL_HAS_ALLOCATE_AT_LEAST
    int buffer[3] = {};
    LocalAllocator alloc{buffer};
    const auto result = s::allocate_at_least(alloc, 2);
    out[0] = result.ptr == buffer;
    out[1] = static_cast<int>(result.count);
    #else
    out[0] = -1;
    #endif
}
```

## 关联API

- [语言模式与兼容性](../../../../guide/cpp_compatibility.md)
- [本头文件的接口列表](asc_std_version.md)
