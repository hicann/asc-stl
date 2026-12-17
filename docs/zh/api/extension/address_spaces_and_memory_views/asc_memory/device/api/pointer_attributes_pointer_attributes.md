# `asc::pointer_attributes::pointer_attributes`

## 产品支持情况

Host。查询实际分配属性需要 ACL 运行时。

## 功能说明

保存 Host 查询得到的位置、设备或 NUMA 标识、页大小和分配区间。

头文件 `<asc/memory>`。实验接口要求将 `experimental/include` 放在 `include` 之前。

## 声明

```cpp
pointer_attributes() noexcept = default;
```

## 参数说明

无。

## 约束说明

先检查 query_pointer_attributes 的状态。可选属性可能缺失，allocation() 返回的区间查询状态也应单独检查。

## 调用示例

```cpp
#include <asc/memory>

bool fits_output(const void* ptr, asc::std::size_t bytes)
{
    asc::pointer_attributes attrs;
    if (!asc::query_pointer_attributes(ptr, attrs).success()) return false;
    const auto range = attrs.allocation();
    if (!range) return false;
    const asc::allocation_range& buffer = *range;
    return ptr == buffer.base && bytes <= buffer.size_bytes;
}
```

## 关联 API

- [头文件声明](../../../../../../../../experimental/include/asc/__memory/pointer_attributes.h)
- [指针属性查询](../pointer.md)
