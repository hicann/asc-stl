# asc::std::nullptr_t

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

头文件路径为：`<asc/std/cstddef>`。

`asc::std::nullptr_t` 空指针字面量 nullptr 的类型，可以转换为空对象指针或空成员指针。

标准语义参考：[cppreference `cstddef`](https://en.cppreference.com/w/cpp/header/cstddef)。

## 声明

```cpp
namespace asc::std {
using nullptr_t = decltype(nullptr);
} // namespace asc::std
```

## 约束说明

该类型本身不是指针类型；转换后得到目标指针类型的空值。

## 调用示例

### SIMT 编程：为可选掩码提供空值重载

掩码阈值算子可以按掩码筛选元素，也可以处理全部输入。辅助函数的指针重载读取该元素的掩码，`asc::std::nullptr_t` 重载直接允许该元素通过。下面用字面量 `nullptr` 选择后一条路径。一个线程处理一个整数，阈值为 5，输入 `[4, 5, 9]` 得到 `[0, 1, 1]`。

按一维网格启动至少 `count` 个线程。输入有 `count` 个元素，输出有 `count` 个元素，两者使用独立缓冲区。

```cpp
#include <asc/std/cstddef>

__aicore__ inline bool enabled_at(const unsigned char* mask, asc::std::size_t i)
{
    return mask[i] != 0;
}

__aicore__ inline bool enabled_at(asc::std::nullptr_t, asc::std::size_t)
{
    return true;
}

__global__ void threshold_without_mask(const int* input, unsigned char* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    output[i] = enabled_at(nullptr, i) && input[i] >= 5 ? 1 : 0;
}
```

## 关联API

- [本头文件的接口列表](asc_std_cstddef.md)
