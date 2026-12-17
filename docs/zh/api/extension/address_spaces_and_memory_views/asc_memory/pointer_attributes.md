# asc::pointer_attributes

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

头文件为 `<asc/memory>`。

记录指针所属的内存空间（`space`）、主机和设备是否可以访问（`host_accessible`、`device_accessible`），以及分配区间的字节数（`allocation_bytes`）。

## 声明

```cpp
namespace asc {
class pointer_attributes {
public:
    memory_space space{memory_space::local};
    bool host_accessible{false};
    bool device_accessible{false};
    __SIZE_TYPE__ allocation_bytes{0};
};
} // namespace asc
```

## 约束说明

- 属性对象仅描述查询结果，不拥有或延长指针及其底层分配的生命周期。

## 调用示例

Host 端在已填好的属性记录上检查输入能否直接读取。对于 Host 可访问的 64 字节区域，请求 48 字节返回 true，请求 80 字节返回 false。

```cpp
#include <asc/memory>

bool can_stage_input(const asc::pointer_attributes& attributes, unsigned bytes)
{
    return attributes.host_accessible && attributes.allocation_bytes >= bytes;
}
```

## 关联API

- [本头文件的接口列表](asc_memory.md)
