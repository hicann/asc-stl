# 指针属性查询

## 产品支持情况

- Ascend 950PR、950DT 系列。

## 功能说明

头文件为 `<asc/memory>`。仅在 Host 查询指针的位置、设备、NUMA 节点、页大小和分配区间。

## 接口原型

```cpp
namespace asc {
enum class pointer_location { unknown, host, device, unregistered, managed, host_numa };
struct allocation_range {
    const void* base = nullptr;
    asc::std::size_t size_bytes = 0;
};
struct pointer_attributes {
    pointer_attributes() noexcept = default;
    pointer_location location() const noexcept;
    asc::std::optional<asc::std::uint32_t> device_id() const noexcept;
    asc::std::optional<asc::std::uint32_t> numa_node() const noexcept;
    asc::std::optional<asc::std::size_t> page_size() const noexcept;
    result<allocation_range> allocation() const;
};
status query_pointer_attributes(const void* pointer, pointer_attributes& output);
}  // namespace asc
```

## 参数说明

| 参数 | 说明 |
| --- | --- |
| pointer、output | 待查指针和接收结果的对象。使用 location()、device_id()、numa_node()、page_size()、allocation() 读取属性。 |

## 返回值说明

空指针返回 `invalid_argument`。未启用 ACL，或运行时返回了未识别的位置类型，返回 `unsupported`。读取指针属性失败时返回 `backend_error` 和底层错误码。

属性查询成功后，分配区间仍可能单独查询失败。调用 `allocation()` 时要检查它自己的返回结果。

## 约束说明

仅在主机调用。设备侧判断地址属于 GM 还是 UB，见[地址空间查询](address.md)。

## 在 Host 核对算子输出缓冲区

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

## 关联API

- [本头文件的接口列表](../device_apis.md)

## 逐项 API 参考

- [`allocation_range`](api/allocation_range.md)
- [`pointer_attributes`](api/pointer_attributes.md)
- [`pointer_location`](api/pointer_location.md)
- [`query_pointer_attributes`](api/query_pointer_attributes.md)
