# `asc::pointer_attributes::location`

## 产品支持情况

Host。查询实际分配属性需要 ACL 运行时。

## 功能说明

返回最近一次成功查询记录的指针位置。

头文件 `<asc/memory>`。实验接口要求将 `experimental/include` 放在 `include` 之前。

## 声明

```cpp
pointer_location location() const noexcept;
```

## 参数说明

无。

## 返回值说明

返回最近一次成功查询记录的指针位置。

## 约束说明

先检查 query_pointer_attributes 的状态。可选属性可能缺失，allocation() 返回的区间查询状态也应单独检查。

## 调用示例

```cpp
#include <asc/memory>

bool is_device_buffer(const void* p)
{
    asc::pointer_attributes attrs;
    return asc::query_pointer_attributes(p, attrs).success() && attrs.location() == asc::pointer_location::device;
}
```

## 关联 API

- [头文件声明](../../../../../../../../experimental/include/asc/__memory/pointer_attributes.h)
- [指针属性查询](../pointer.md)
