# `asc::pointer_attributes::page_size`

## 产品支持情况

Host。查询实际分配属性需要 ACL 运行时。

## 功能说明

若运行时提供页大小，返回以字节为单位的值。

头文件 `<asc/memory>`。实验接口要求将 `experimental/include` 放在 `include` 之前。

## 声明

```cpp
asc::std::optional<asc::std::size_t> page_size() const noexcept;
```

## 参数说明

无。

## 返回值说明

若运行时提供页大小，返回以字节为单位的值。

## 约束说明

先检查 query_pointer_attributes 的状态。可选属性可能缺失，allocation() 返回的区间查询状态也应单独检查。

## 调用示例

```cpp
#include <asc/memory>

auto buffer_page_bytes(const void* input)
{
    asc::pointer_attributes attrs;
    if (!asc::query_pointer_attributes(input, attrs).success()) return decltype(attrs.page_size()){};
    return attrs.page_size();
}
```

## 关联 API

- [头文件声明](../../../../../../../../experimental/include/asc/__memory/pointer_attributes.h)
- [指针属性查询](../pointer.md)
