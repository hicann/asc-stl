# asc::std::ldiv_t::rem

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

头文件路径为：`<asc/std/cstdlib>`。

`asc::std::ldiv_t::rem`保存整数除法结果的余数。

标准语义参考：[cppreference `cstdlib`](https://en.cppreference.com/w/cpp/header/cstdlib)。

## 声明

所属类型：[`asc::std::ldiv_t`](ldiv_t.md)。

```cpp
long rem;
```

## 约束说明

成员按名称访问。rem 为零或与被除数同号。

## 调用示例

### SIMT · 提取传输条带内的字节偏移

对每个非负字节地址偏移，用 `rem` 求它在 32 字节条带内的位置。一维网格每线程处理一项。对输入 `[31, 32, 64, 67]`，连续输出 `[31, 0, 0, 3]`。

```cpp
#include <asc/std/cstdlib>
#include <asc/std/cstddef>

__global__ void stripe_offset(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const long position = input[i];
    const asc::std::ldiv_t location = asc::std::ldiv(position, 32L);
    output[i] = static_cast<int>(location.rem);
}
```

## 关联API

- [`asc::std::ldiv_t`](ldiv_t.md)
- [本头文件的接口列表](asc_std_cstdlib.md)
