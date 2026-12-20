# asc::to_dlpack_tensor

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

头文件路径为：`<asc/mdspan>`。

`asc::to_dlpack_tensor`把兼容的mdspan视图转换为DLPack张量描述。

## 函数原型

```cpp
namespace asc {
template <class Element, class Extents, class Layout, class Accessor>
bool to_dlpack_tensor(const asc::std::mdspan<Element, Extents, Layout, Accessor>& view, DLDeviceType device_type,
    int device_id, asc::dlpack_tensor<Extents::rank()>& output) noexcept;
}  // namespace asc
```

## 参数说明

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `Element` | 视图的元素类型；须属于DLPack桥接支持的元素类型集合，否则转换返回false。 |
| `Extents` | 视图的维度说明类型；其rank()决定输出张量的秩。 |
| `Layout` | 视图的布局映射类型；其逐维步长被写入输出张量的步长数组。 |
| `Accessor` | 视图的访问器类型；随mdspan一并参与推导，不改变转换结果。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `view` | 输入 | 被转换的mdspan视图（非拥有）；其数据指针须非空，否则返回false。转换仅借用其数据地址，不获得存储所有权。 |
| `device_type` | 输入 | 输出张量记录的设备类型（DLDeviceType枚举值）；仅接受kDLCPU与kDLExtDev，其它取值返回false。 |
| `device_id` | 输入 | 输出张量记录的设备编号（int），原样写入其设备描述，不做校验。 |
| `output` | 输出 | 接收DLPack张量描述的输出对象（`dlpack_tensor<Extents::rank()>`）；成功时写入数据指针、设备、维数、dtype及逐维形状与步长（byte_offset置0），失败时不改动。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `bool` | 条件成立时返回`true`，否则返回`false`。 |

## 约束说明

- 各维长度或无符号步长超出 `int64_t` 上限时返回 `false`，并保持 `output` 不变。导出时保留映射的负步长。
- DLPack桥接仅在可包含真实`<dlpack/dlpack.h>`时提供，且仅在Host调用；转换不分配或接管数据。

- 输出data指向视图逻辑零坐标对应的地址，包含宽松布局的origin偏移；byte_offset为0，形状和步长由output保存。
- 导出张量只借用数据；output及原数据均须覆盖使用期。设备类型须由调用方按实际存储指定，逐维大小与步长须能由DLPack的int64_t表示。


## 调用示例

DLPack桥接接口仅在提供DLPack头文件时可用；以下Host片段借用调用方管理的视图和张量存储。

```cpp
#include <asc/mdspan>
#include <dlpack/dlpack.h>

bool example()
{
    int values[4] = {10, 20, 30, 40};
    using extents_type = asc::std::extents<asc::std::size_t, 2, 2>;
    asc::host_mdspan<int, extents_type> view(values);
    asc::dlpack_tensor<2> output;
    if (!asc::to_dlpack_tensor(view, kDLCPU, 0, output)) return false;
    const DLTensor tensor = output.get();
    return tensor.data == values && tensor.device.device_type == kDLCPU && tensor.device.device_id == 0 &&
        tensor.ndim == 2 && tensor.dtype.code == kDLInt && tensor.dtype.bits == 32 && tensor.dtype.lanes == 1 &&
        tensor.shape[0] == 2 && tensor.shape[1] == 2 && tensor.strides[0] == 2 && tensor.strides[1] == 1 &&
        tensor.byte_offset == 0 && static_cast<int*>(tensor.data)[3] == 40;
}
```

## 关联API

- [本头文件的接口列表](asc_mdspan.md)
