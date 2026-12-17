# 头文件asc/memory

[按名称查看每个 API 的原型、参数与示例](api_reference.md)

查询地址所属的内存空间，借用连续内存，并检查指定的对齐要求。

连续视图的构造和读写见[标准侧 span](../../../standard/containers/asc_std_span/span.md)。

[张量借用、地址查询和按下标访存的拓展侧接口与示例](device_apis.md)

## 使用方式

[头文件声明](../../../../../../include/asc/memory)

```cpp
#include <asc/memory>
```

## API列表

| API | 类型 | C++ 模式 | 可用位置 | 产品支持 |
| --- | --- | --- | --- | --- |
| [asc::aligned_size](aligned_size.md) | 函数模板 | C++17+ | Host、SIMD、SIMT | Ascend 950 |
| [asc::arena_allocator](arena_allocator.md) | 类模板 | C++17+ | Host、SIMD、SIMT | Ascend 950 |
| [asc::gm_span](gm_span.md) | 类模板 | C++17+ | Host、SIMD、SIMT | Ascend 950 |
| [asc::is_aligned](is_aligned.md) | 函数模板 | C++17+ | Host、SIMD、SIMT | Ascend 950 |
| [asc::memory_space](memory_space.md) | 枚举 | C++17+ | Host、SIMD、SIMT | Ascend 950 |
| [asc::memory_space_of](memory_space_of.md) | 类模板 | C++17+ | GM 类型可用于 Host、SIMD、SIMT，UB 类型可用于 Host、SIMD | Ascend 950 |
| [asc::memory_space_of_v](memory_space_of_v.md) | 变量模板 | C++17+ | 同 `memory_space_of<T>` | Ascend 950 |
| [asc::monotonic_arena](monotonic_arena.md) | 类 | C++17+ | Host、SIMD、SIMT | Ascend 950 |
| [asc::pointer_attributes](pointer_attributes.md) | 类 | C++17+ | Host、SIMD、SIMT | Ascend 950 |
| [asc::temporary_storage_ref](temporary_storage_ref.md) | 类 | C++17+ | Host、SIMD、SIMT | Ascend 950 |
| [asc::ub_span](ub_span.md) | 类模板 | C++17+ | Host、SIMD | Ascend 950 |
