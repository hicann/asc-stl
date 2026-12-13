# asc::warp_ballot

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

头文件为 `<asc/warp>`。

收集当前 Warp 中各活动线程的判断结果。第 i 位为 1 表示线程 i 的判断为真。

## 函数原型

```cpp
namespace asc {
asc::lane_mask warp_ballot(bool predicate) noexcept;
}  // namespace asc
```

## 参数说明

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `predicate` | 输入 | 本线程投出的一票，类型为 `bool`。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `asc::lane_mask` | 第 i 位为 1 表示 lane i 参加了本次投票并传入 `true`，其余位为 0。 |

## 约束说明

同一 Warp 中，执行到这次调用的线程同步投票，每个参与线程都得到相同的结果。在分支中调用时，只统计进入该分支的线程。

底层 [asc_ballot](https://asc.gitcode.com/api/SIMT-API/Warp_functions/Warp_vote_functions/asc_ballot.html) 只接收判断值。CUDA 的 `__ballot_sync(mask, predicate)` 可显式指定参与线程。当前 950 的此项能力不完整，显式参与掩码需等待后续硬件支持。

## 调用示例

把每个采样点的阈值判断压缩为一位，每个 Warp 输出一个 32 位字。使用一维启动，每块 32 个线程，块数为元素数除以 32 后向上取整。

```cpp
#include <asc/warp>

__global__ void PackThresholdBits(const float* input, unsigned* hit_bits, unsigned n, float threshold)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= n) {
        return;
    }
    const auto result = asc::warp_ballot(input[i] > threshold).value();
    if (threadIdx.x == 0) {
        hit_bits[blockIdx.x] = result;
    }
}
```

**预期结果**　输入 {3, -1, 4, 0}、阈值 2 时，hit_bits[0] 为 0x5。

## 关联API

- [活动线程投票与尾块示例](device/mask.md)
- [`asc::lane_mask`](lane_mask.md)
