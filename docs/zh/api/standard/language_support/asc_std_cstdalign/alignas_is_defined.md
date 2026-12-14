# __alignas_is_defined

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

头文件为 `<asc/std/cstdalign>`。

`__alignas_is_defined` 是 C++17 的兼容宏。`alignas(16)` 可以给类型指定 16 字节对齐，`alignof(T)` 可以读取类型 `T` 的对齐字节数。这些语言特性在 C++17 和 C++20 下均可直接使用。

## 声明

C++17 下，首次定义为整数常量 1。直接写宏名，无需括号。

```cpp
#define __alignas_is_defined 1
```

## 约束说明

C++20 下仍可包含该头文件，但头文件不会新增此宏。如果包含前已经定义了该宏，两种模式都会保留原值。

## 调用示例

### SIMT · 为分块描述符安排对齐的工作区偏移

每线程将一个候选字节偏移向上取整到描述符类型的对齐边界。偏移限制在 0 到 `INT_MAX-15`。当 C++17 兼容宏可见时，编译期核对它的值。两档标准都用 `alignof` 获得实际对齐量。一维网格覆盖 `count` 项。`[0, 1, 16, 17]` 得到 `[0, 16, 16, 32]`。

```cpp
#include <asc/std/cstdalign>
#include <asc/std/cstddef>

__global__ void descriptor_offsets(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    struct alignas(16) Descriptor {
        unsigned start, length;
    };
#if defined(__alignas_is_defined)
    static_assert(__alignas_is_defined == 1);
#endif
    constexpr unsigned alignment = alignof(Descriptor);
    const unsigned offset = static_cast<unsigned>(input[i]);
    output[i] = static_cast<int>((offset + alignment - 1) / alignment * alignment);
}
```

## 关联API

- [本头文件的接口列表](asc_std_cstdalign.md)
