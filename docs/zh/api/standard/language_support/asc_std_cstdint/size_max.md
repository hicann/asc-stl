# SIZE_MAX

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

`SIZE_MAX`给出 `size_t` 的可表示上限，以整数常量表达式提供。

标准语义参考：[cppreference `cstdint`](https://en.cppreference.com/w/cpp/header/cstdint)。

## 声明

本宏由平台头文件提供，公开头文件保留其拼写和值，不另造替代宏名。

```cpp
#include <asc/std/cstdint>
```

## 约束说明

计算缓冲区字节数时，若 `count > SIZE_MAX / sizeof(T)`，则 `count * sizeof(T)` 超出 `size_t` 的范围。

## 调用示例

### SIMT 编程：计算含头记录的大小

使用一维网格覆盖 `count` 个任务，每个有效线程负责一项。每条记录由 8 字节头和可变长载荷组成。先把载荷长度与 `SIZE_MAX - 8` 比较，确认可表示后才做加法。合法总长至少为 8，因此用 0 表示溢出。输入 `[0,1,SIZE_MAX-8,SIZE_MAX-7,SIZE_MAX]` 得到 `[8,9,SIZE_MAX,0,0]`，无需分配这些大小的内存。

```cpp
#include <asc/std/cstdint>
#include <asc/std/cstddef>

__global__ void record_byte_sizes(const asc::std::size_t* payload_sizes, asc::std::size_t* bytes, unsigned count)
{
    const auto i = static_cast<asc::std::uint64_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    constexpr asc::std::size_t header = 8;
    const auto payload = payload_sizes[i];
    bytes[i] = payload > SIZE_MAX - header ? 0 : payload + header;
}
```

## 关联API

- [本头文件的接口列表](asc_std_cstdint.md)
