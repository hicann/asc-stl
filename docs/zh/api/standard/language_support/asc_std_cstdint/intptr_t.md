# asc::std::intptr_t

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

头文件路径为：`<asc/std/cstdint>`。

`asc::std::intptr_t`是可保存 `void*` 转换结果的有符号整数类型。转换回 `void*` 后，结果与原来的指针相等。

标准语义参考：[cppreference `cstdint`](https://en.cppreference.com/w/cpp/header/cstdint)。

## 声明

```cpp
namespace asc::std {
using ::intptr_t;
} // namespace asc::std
```

## 约束说明

可将有效的对象指针转为 `void*` 再做往返转换。整数值本身无法说明地址上是否有可访问的对象。

## 调用示例

### SIMT 编程：保存并使用行首地址

使用一维网格覆盖 `count` 个任务，每个有效线程负责一项。分段算子的描述符有一个有符号整数字段，用来保存输入行的起始地址。此处每行两个 `int32_t` 元素。第一个 Kernel 从 `2 × count` 项输入构建 `count` 个 `intptr_t` 地址，后续 Kernel 按这些描述符读每行首项。两次调用使用同一条流、同一个设备地址空间，输入缓冲区在第二次调用完成前保持有效。输入行 `[[3,8],[-2,5],[9,7],[0,4]]` 得到 `[3,-2,9,0]`。

```cpp
#include <asc/std/cstdint>

__global__ void pack_row_starts(const asc::std::int32_t* rows, asc::std::intptr_t* starts, unsigned count)
{
    const auto i = static_cast<asc::std::uint64_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const void* first = rows + i * 2;
    starts[i] = reinterpret_cast<asc::std::intptr_t>(first);
}

__global__ void gather_row_heads(const asc::std::intptr_t* starts, asc::std::int32_t* heads, unsigned count)
{
    const auto i = static_cast<asc::std::uint64_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i < count) {
        const void* first = reinterpret_cast<const void*>(starts[i]);
        heads[i] = *static_cast<const asc::std::int32_t*>(first);
    }
}
```

## 关联API

- [本头文件的接口列表](asc_std_cstdint.md)
