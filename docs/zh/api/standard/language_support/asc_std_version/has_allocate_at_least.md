# CANN_ASC_STL_HAS_ALLOCATE_AT_LEAST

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

包含 `<asc/std/version>` 后，检查 `CANN_ASC_STL_HAS_ALLOCATE_AT_LEAST` 可以判断当前配置能否通过分配器请求至少指定数量的元素。

## 声明

这是一个无参数的整型宏。从 C++17 起可在 `#if` 中直接写宏名。

## 约束说明

本版本在 C++17 和 C++20 下均将该宏定义为 1。

## 调用示例

为行宽和填充量申请两个槽。调用者为单次申请准备两个 int，分配器使用这块存储；备用分支直接写入相同的两个槽。 输入 [3, 0, 9]，输出 [7, 4, 13]。

```cpp
#include <asc/std/version>
#include <asc/std/cstddef>
#if CANN_ASC_STL_HAS_ALLOCATE_AT_LEAST
#include <asc/std/memory>
#endif

struct RowSlots {
    using value_type = int;
    int* slots;
    CANN_ASC_STL_API int* allocate(asc::std::size_t n) noexcept
    {
        return n == 2 ? slots : nullptr;
    }
};

__global__ void select_has_allocate_at_least(const int* input, int* output, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    int slots[2];
#if CANN_ASC_STL_HAS_ALLOCATE_AT_LEAST
    RowSlots allocator{slots};
    const auto pair = asc::std::allocate_at_least(allocator, 2);
    pair.ptr[0] = input[row];
    pair.ptr[1] = 4;
    output[row] = pair.ptr[0] + pair.ptr[1];
#else
    slots[0] = input[row];
    slots[1] = 4;
    output[row] = slots[0] + slots[1];
#endif
}
```

## 关联API

- [语言模式与兼容性](../../../../guide/cpp_compatibility.md)
- [本头文件的接口列表](asc_std_version.md)
