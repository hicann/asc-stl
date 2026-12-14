# asc::std::is_execution_policy_v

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

头文件为 `<asc/std/execution>`。

给定类型 `T`，在编译时判断它是否为四个执行策略类型之一。

标准语义参考：[cppreference `execution`](https://en.cppreference.com/w/cpp/header/execution)。

## 声明

```cpp
namespace asc::std {
template <class T>
inline constexpr bool is_execution_policy_v = asc::std::is_execution_policy<T>::value;
}  // namespace asc::std
```

## 约束说明

若传入策略常量或引用的声明类型，请先确定是否需要移除顶层 `const` 和引用。此特征直接检查给定的类型。

## 调用示例

### SIMD 编程：约束峰值合并的调度入口

启动两个向量核。调用方的 process 根据并行策略按核号交错分配各行，行之间互不依赖。计算逐分量合并两路峰值。 策略参数去除引用和 cv 限定后再检查。 策略标记由该内核解释，示例直接调用 Ascend C 向量指令。

GM 基址至少按 32 字节对齐，每行占 64 个 float（256 字节），输入和输出各有 rows 个物理行。columns 为 1 到 64 时，掩码仅修改前 columns 列，最后一行也按完整物理行搬运；其余列保留第一路输入值。rows 或 columns 为零以及 columns 超过 64 时不写输出。MTE2 完成读取后 V 才计算，V 完成后 MTE3 写回；复用同一 UB 前等待上一行的 MTE3。 当 columns = 2，第一路两行分别以 [2,−3]、[1,4] 开头，第二路以 [5,1]、[2,−6] 开头时，输出两行的有效列为 [5,1], [2,4]。 标量单元 S 只发起搬运和循环控制；UB 数据由 MTE 和 V 交接。内核返回前用 asc_sync 等待已发出的操作。

```cpp
#include <asc/std/execution>
#include <asc/std/type_traits>
#include "c_api/asc_simd.h"

namespace is_execution_policy_v_simd_detail {
__simd_vf__ inline void transform(__ubuf__ float* values, __ubuf__ float* rhs, unsigned valid)
{
    vector_bool active = asc_update_mask_b32(valid);
    vector_float current, result;
    asc_loadalign(current, values);
    vector_float other;
    asc_loadalign(other, rhs);
    asc_max(result, current, other, active);
    asc_storealign(values, result, active);
}

template<class Policy>
__aicore__ void process(Policy&&, __gm__ float* input, __gm__ float* rhs,
    __gm__ float* output, unsigned rows, unsigned columns)
{
    using Tag = asc::std::remove_cv_t<asc::std::remove_reference_t<Policy>>;
    static_assert(asc::std::is_execution_policy_v<Tag>);
    static_assert(!asc::std::is_execution_policy_v<int>);
    constexpr bool split_rows = asc::std::is_same_v<Tag, asc::std::execution::parallel_policy> ||
        asc::std::is_same_v<Tag, asc::std::execution::parallel_unsequenced_policy>;
    if ((!split_rows && block_idx != 0) || columns == 0 || columns > 64) {
        return;
    }
    const unsigned first = split_rows ? static_cast<unsigned>(block_idx) : 0;
    const unsigned stride = split_rows ? static_cast<unsigned>(block_num) : 1;
    asc_init();
    __ubuf__ float values[64];
    __ubuf__ float other[64];
    for (unsigned long long row = first; row < rows; row += stride) {
        const auto offset = 64 * row;
        asc_copy_gm2ub(values, input + offset, sizeof(values));
        asc_copy_gm2ub(other, rhs + offset, sizeof(other));
        asc_sync_notify(PIPE_MTE2, PIPE_V, EVENT_ID0);
        asc_sync_wait(PIPE_MTE2, PIPE_V, EVENT_ID0);
        transform(values, other, columns);
        asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
        asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
        asc_copy_ub2gm(output + offset, values, sizeof(values));
        asc_sync_notify(PIPE_MTE3, PIPE_MTE2, EVENT_ID0);
        asc_sync_wait(PIPE_MTE3, PIPE_MTE2, EVENT_ID0);
    }
    asc_sync();
}
}

__global__ __vector__ void is_execution_policy_v_tiles_simd(__gm__ float* input, __gm__ float* rhs,
    __gm__ float* output, unsigned rows, unsigned columns)
{
    is_execution_policy_v_simd_detail::process(asc::std::execution::par, input, rhs, output, rows, columns);
}
```

### SIMT 编程：约束并行行和入口

变量模板检查归一化后的策略参数，同时排除普通索引和未经归一化的常量。输入 [2,5,4,3,1,8] 输出 [11,12]。

示例启动一个含 32 个线程的线程块，由线程按步长分配各行。 `process` 是本例提供的策略入口。工作项的分工由核函数实现，策略参数本身不启动工作项。

```cpp
#include <asc/std/execution>
#include <asc/std/type_traits>
#include "simt_api/asc_simt.h"

namespace is_execution_policy_v_rows_simt_detail {
template<class Policy>
CANN_ASC_STL_SIMT_API void process(Policy&&, const int* row, int* dst)
{
    using Bare = asc::std::remove_cv_t<asc::std::remove_reference_t<Policy>>;
    static_assert(asc::std::is_execution_policy_v<Bare>);
    static_assert(!asc::std::is_execution_policy_v<int>);
    static_assert(!asc::std::is_execution_policy_v<decltype(asc::std::execution::par)>);
    dst[0] = row[0] + row[1] + row[2];
}
}

__global__ void is_execution_policy_v_rows_simt(const int* input, int* output, unsigned rows)
{
    const unsigned first = blockIdx.x * blockDim.x + threadIdx.x;
    const unsigned stride = blockDim.x * gridDim.x;
    for (unsigned row = first; row < rows; row += stride) {
        is_execution_policy_v_rows_simt_detail::process(asc::std::execution::par, input + 3 * row, output + 1 * row);
    }
}
```

## 关联API

- [本头文件的接口列表](asc_std_execution.md)
