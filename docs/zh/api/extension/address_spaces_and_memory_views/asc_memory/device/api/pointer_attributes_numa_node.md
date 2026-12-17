# `asc::pointer_attributes::numa_node`

## 产品支持情况

Host。查询实际分配属性需要 ACL 运行时。

## 功能说明

当位置为 host_numa 时返回可选 NUMA 节点号。

头文件 `<asc/memory>`。实验接口要求将 `experimental/include` 放在 `include` 之前。

## 声明

```cpp
asc::std::optional<asc::std::uint32_t> numa_node() const noexcept;
```

## 参数说明

无。

## 返回值说明

当位置为 host_numa 时返回可选 NUMA 节点号。

## 约束说明

先检查 query_pointer_attributes 的状态。可选属性可能缺失，allocation() 返回的区间查询状态也应单独检查。

## 调用示例

```cpp
#include <asc/memory>

auto input_node(const void* input)
{
    asc::pointer_attributes attrs;
    if (!asc::query_pointer_attributes(input, attrs).success()) return decltype(attrs.numa_node()){};
    return attrs.numa_node();
}
```

## 关联 API

- [头文件声明](../../../../../../../../experimental/include/asc/__memory/pointer_attributes.h)
- [指针属性查询](../pointer.md)
