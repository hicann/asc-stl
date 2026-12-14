# asc::std::uintptr_t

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

`asc::std::uintptr_t`是可保存 `void*` 转换结果的无符号整数类型。转换回 `void*` 后，结果与原来的指针相等。

标准语义参考：[cppreference `cstdint`](https://en.cppreference.com/w/cpp/header/cstdint)。

## 声明

```cpp
namespace asc::std {
using ::uintptr_t;
} // namespace asc::std
```

## 约束说明

可将有效的对象指针转为 `void*` 再做往返转换。整数值本身无法说明地址上是否有可访问的对象。

## 调用示例

### SIMT 编程：标记对齐位置

使用一维网格覆盖 `count` 个任务，每个有效线程负责一项。为后续成组加载标出 16 字节对齐的输入位置。将每个 `uint32_t` 的有效地址转成 `uintptr_t`，对 16 取余，不需要读取采样值。若输入起点按 16 字节对齐，前 8 个位置输出 `[1,0,0,0,1,0,0,0]`。该标志只检查对齐，调用方仍须检查可读长度。

```cpp
#include <asc/std/cstdint>

__global__ void mark_aligned_samples(const asc::std::uint32_t* samples, asc::std::uint8_t* aligned, unsigned count)
{
    const auto i = static_cast<asc::std::uint64_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const auto address = reinterpret_cast<asc::std::uintptr_t>(samples + i);
    aligned[i] = (address % 16 == 0);
}
```

## 关联API

- [本头文件的接口列表](asc_std_cstdint.md)
