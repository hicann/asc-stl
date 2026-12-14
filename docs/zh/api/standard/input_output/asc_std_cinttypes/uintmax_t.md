# asc::std::uintmax_t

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

可包含 `<asc/std/cinttypes>` 或 `<asc/std/cstdint>`。

`asc::std::uintmax_t` 可以表示目标上任何标准无符号整数类型的值。950PR 使用 `unsigned long`。

## 声明

当前目标编译器给出该类型的底层整数类型。

```cpp
namespace asc::std {
using uintmax_t = __UINTMAX_TYPE__;
}
```

## 约束说明

uintmax_t 为无符号整数，算术结果按该类型的取值范围取模。

## 调用示例

### SIMT 编程：为带行间距的张量生成字节偏移

索引预处理时，每个线程将一个 32 位无符号行号乘以行间距，生成对应行相对张量起点的字节偏移。先将行号扩展到 `asc::std::uintmax_t` 再乘，能保留超过 32 位的结果。两个因子都是 32 位无符号值，它们的积能用 950PR 的 64 位 `uintmax_t` 表示。

`rows` 和 `offsets` 各有 `count` 个元素，用一维网格覆盖全部行号。例如 `rows = [0, 65536, 65537]`、`row_stride_bytes = 65536` 时，输出为 `[0, 4294967296, 4295032832]`。Kernel 只生成偏移表，无需分配该偏移描述的整张张量。

```cpp
#include <asc/std/cinttypes>

__global__ void row_byte_offsets(const unsigned* rows, asc::std::uintmax_t* offsets,
                                 unsigned count, unsigned row_stride_bytes)
{
    const auto i = static_cast<asc::std::uintmax_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    offsets[i] = static_cast<asc::std::uintmax_t>(rows[i]) * row_stride_bytes;
}
```

## 关联API

- [在向量核控制段计算并打印超过 32 位的行偏移。](priumax.md)
- [本头文件的接口列表](asc_std_cinttypes.md)
