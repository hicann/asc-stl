# `asc::pointer_attributes::allocation`

## 产品支持情况

Host。查询实际分配属性需要 ACL 运行时。

## 功能说明

返回分配区间或该区间查询的错误状态。

头文件 `<asc/memory>`。实验接口要求将 `experimental/include` 放在 `include` 之前。

## 声明

```cpp
result<allocation_range> allocation() const;
```

## 参数说明

无。

## 返回值说明

返回分配区间或该区间查询的错误状态。

## 约束说明

属性查询成功后，分配区间仍可能单独查询失败。调用 `allocation()` 时要检查它自己的返回结果。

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
