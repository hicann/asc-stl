# `asc::temporary_storage_ref::temporary_storage_ref`

## 产品支持情况

C++17 / C++20。

## 功能说明

构造非拥有的临时存储视图。

头文件 `<asc/memory>`。实验接口要求将 `experimental/include` 放在 `include` 之前。

## 声明

```cpp
constexpr temporary_storage_ref() noexcept = default;

constexpr temporary_storage_ref(void* data, asc::std::size_t size, memory_space space) noexcept;
```

## 参数说明

| 参数 | 含义 |
| --- | --- |
| `size` | 以字节为单位的长度。 |
| `space` | 存储所属的内存空间。 |

## 约束说明

此视图只记录已有存储的地址、长度和空间。调用方负责分配、对齐和释放存储。

## 调用示例

```cpp
#include <asc/memory>

bool can_stage_tile(void* data, asc::std::size_t bytes)
{
    asc::temporary_storage_ref tile(data, bytes, asc::memory_space::local);
    return !tile.empty() && tile.data() == data && tile.size_bytes() >= 32 && tile.space() == asc::memory_space::local;
}
```

## 关联 API

- [头文件声明](../../../../../../../../include/asc/__memory/storage_ref.h)
- [地址空间、对齐与临时存储](../address.md)
