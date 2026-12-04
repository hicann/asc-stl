# asc::std::align_val_t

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

该枚举以字节为单位表示对齐值。全局 placement new 接收调用方提供的地址；调用方负责让该地址满足对象要求的对齐。

标准语义参考：[cppreference `new`](https://en.cppreference.com/w/cpp/header/new)。

## 声明

底层类型是编译器给出的size_t类型；这是ASC-STL自身的作用域枚举。

```cpp
namespace asc::std {
enum class align_val_t : __SIZE_TYPE__ {};
}
```

## 约束说明

- 对齐的字节数及存储容量须满足目标类型的要求。仅构造此枚举不会分配或对齐存储。

## 调用示例

`out` 指向可容纳 4 个 `int` 的全局内存。align_val_t 是以字节表示对齐值的强类型枚举。示例辅助函数接收已对齐的 32 字节缓冲区，并仅检查该使用场景要求的地址对齐及容量。枚举值 32 本身不会改变存储布局。预期写入 `[32, 0, 1, 0]`。

```cpp
#include <asc/std/new>
#include <asc/std/cstddef>

namespace s = asc::std;

CANN_ASC_STL_API bool reserve(unsigned char* storage, s::size_t bytes, s::align_val_t alignment)
{
    using address_type = __UINTPTR_TYPE__;
    const auto n = static_cast<s::size_t>(alignment);
    return n == 32 && bytes >= 32 && reinterpret_cast<address_type>(storage) % n == 0;
}

extern "C" __global__ __vector__ void example_new_align_val_t(__gm__ int* out)
{
    alignas(32) unsigned char storage[32]{};
    const s::align_val_t requested{32};
    const s::align_val_t smaller{16};
    out[0] = static_cast<int>(requested);
    out[1] = requested == smaller;
    out[2] = static_cast<int>(reserve(storage, sizeof(storage), requested));
    out[3] = static_cast<int>(reserve(storage, 8, requested));
}
```

## 关联API

- [本头文件的接口列表](asc_std_new.md)
