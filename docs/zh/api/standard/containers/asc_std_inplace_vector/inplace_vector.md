# asc::std::inplace_vector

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

头文件路径为：`<asc/std/inplace_vector>`。

`asc::std::inplace_vector`在对象内的固定容量存储中保存元素。

从 C++17 起，Host 和 Device 均可使用固定容量容器。受检成员仅供开启异常的纯 Host 编译单元使用。

标准语义参考：[cppreference `inplace_vector`](https://en.cppreference.com/w/cpp/header/inplace_vector)。

## 声明

```cpp
namespace asc::std {
template<class T, asc::std::size_t Capacity> class inplace_vector;
} // namespace asc::std
```

## 约束说明

- 元素存储位于容器对象内，不动态分配；Capacity是编译期固定容量。
- [`at`](inplace_vector_at.md)、[`emplace_back`](inplace_vector_emplace_back.md)、[`push_back`](inplace_vector_push_back.md)、[`insert`](inplace_vector_insert.md)、[`reserve`](inplace_vector_reserve.md) 和 [`resize`](inplace_vector_resize.md) 要求开启异常且能使用系统 `<stdexcept>` 的纯 Host 编译单元。禁用异常、定义 `asc_stl_lib_disable_exceptions`、启用 freestanding 或使用毕昇混合编译时，均不声明这些成员。
- 容器不提供 `try_append_range`。
- `try_push_back`和`try_emplace_back`返回`optional<T&>`；容量不足时返回空对象。`unchecked`插入要求调用方事先保证有剩余容量。
- 设备端的元素操作不得抛出异常。Host 端的异常处理规则见各成员说明。`constexpr` 声明不保证整个容器在 C++17 或 C++20 下可用于常量求值。

## 调用示例

### SIMT

每个线程处理一行 4 个候选路由分数，负数表示无效。累加有效分数，作为本行的归一化分母。 对于 [8,-1,5,7]、[-1,-1,-1,-1]、[4,0,1,-1]，结果为 [20, 0, 5]。

```cpp
#include <asc/std/inplace_vector>
#include <asc/std/cstddef>

__global__ void route_class(const int* input, int* output, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    using Candidates = asc::std::inplace_vector<int, 4>;
    Candidates scores;
    for (unsigned col = 0; col < 4; ++col) {
        const int score = input[4 * row + col];
        if (score >= 0) {
            scores.unchecked_push_back(score);
        }
    }
    const Candidates& active = scores;
    int total = 0;
    for (auto it = active.begin(); it != active.end(); ++it) {
        total += *it;
    }
    output[row] = total;
}
```

### SIMD

每核从 4 个 GM 分数中收集非负的路由，再将路由数广播给同一行的 8 个消费分片。输出按 32 字节对齐。三行 [8,-1,5,7]、[-1,-1,-1,-1]、[4,0,1,-1] 分别得到 8 个 3、0、3。

```cpp
#include <asc/std/inplace_vector>
#include <asc/std/cstddef>
#include "c_api/asc_simd.h"

__simd_vf__ inline void fill_counts(__ubuf__ int* dst, int count)
{
    unsigned valid = 8;
    vector_bool mask = asc_update_mask_b32(valid);
    vector_int32_t value;
    asc_duplicate_scalar(value, count, mask);
    asc_storealign(dst, value, mask);
}

__global__ __vector__ void broadcast_route_count(__gm__ int* input, __gm__ int* output, unsigned count)
{
    asc_init();
    const auto row = static_cast<asc::std::size_t>(block_idx);
    if (row >= count) {
        return;
    }
    using Candidates = asc::std::inplace_vector<int, 4>;
    Candidates scores;
    for (unsigned col = 0; col < 4; ++col) {
        const int score = input[4 * row + col];
        if (score >= 0) {
            scores.unchecked_push_back(score);
        }
    }
    __ubuf__ int counts[8];
    fill_counts(counts, static_cast<int>(scores.size()));
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 8 * row, counts, sizeof(counts));
    asc_sync();
}
```

## 关联API

- [本头文件的接口列表](asc_std_inplace_vector.md)
