# asc::memory_space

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

`asc::memory_space`标识内存所在的地址空间，包括Host、GM、UB和线程局部存储。

## 声明

```cpp
namespace asc {
enum class memory_space { host, global, unified_buffer, local };
}  // namespace asc
```

## 约束说明

地址空间标记只描述内存位置。设置这个值不会移动数据。

## 调用示例

清零当前核使用的标量临时缓冲区。传入 16 字节数组时只写这 16 个字节。

```cpp
#include <asc/memory>

__aicore__ inline void clear_local_workspace(unsigned char* buffer, unsigned bytes)
{
    asc::temporary_storage_ref scratch(buffer, bytes, asc::memory_space::local);
    auto* data = static_cast<unsigned char*>(scratch.data());
    for (unsigned i = 0; i < scratch.size_bytes(); ++i) {
        data[i] = 0;
    }
}
```

## 关联API

- [本头文件的接口列表](asc_memory.md)
