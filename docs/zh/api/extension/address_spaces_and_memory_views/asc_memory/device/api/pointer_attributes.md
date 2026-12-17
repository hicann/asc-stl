# `asc::pointer_attributes`

## 产品支持情况

Host。查询实际分配属性需要 ACL 运行时。

## 功能说明

保存 Host 查询得到的位置、设备或 NUMA 标识、页大小和分配区间。

头文件 `<asc/memory>`。实验接口要求将 `experimental/include` 放在 `include` 之前。

## 声明

```cpp
struct pointer_attributes;
```

## 约束说明

先检查 query_pointer_attributes 的状态。可选属性可能缺失，allocation() 返回的区间查询状态也应单独检查。

## 调用示例

算子提交方持有由 aclrtMalloc 返回的分配起点和要写的字节数。开启 asc_stl_lib_experimental_enable_acl=1，先判断该地址是否位于目标设备，再检查整段分配是否足够。传入分配内部地址时，本例返回 false，以免把整块大小误当成剩余容量。

```cpp
#include <asc/memory>

bool accepts_output(const void* base, unsigned device, asc::std::size_t bytes)
{
    asc::pointer_attributes attrs;
    if (!asc::query_pointer_attributes(base, attrs).success()) return false;
    const auto id = attrs.device_id();
    if (!id || *id != device) return false;
    const auto allocation = attrs.allocation();
    return allocation && allocation->base == base && bytes <= allocation->size_bytes;
}
```

[完整场景](../pointer.md)

## 关联 API

- [头文件声明](../../../../../../../../experimental/include/asc/__memory/pointer_attributes.h)
- [指针属性查询](../pointer.md)

## 成员

- [`pointer_attributes`](pointer_attributes_pointer_attributes.md)
- [`location`](pointer_attributes_location.md)
- [`device_id`](pointer_attributes_device_id.md)
- [`numa_node`](pointer_attributes_numa_node.md)
- [`page_size`](pointer_attributes_page_size.md)
- [`allocation`](pointer_attributes_allocation.md)
