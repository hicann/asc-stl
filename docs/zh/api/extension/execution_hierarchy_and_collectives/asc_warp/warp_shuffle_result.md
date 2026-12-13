# asc::warp_shuffle_result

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

`warp_shuffle_result<T>` 保存跨线程读取的结果。先检查 `valid`，为真时可从 `data` 取得源线程的值。

## 声明

```cpp
namespace asc {
template<class T> struct warp_shuffle_result {
    T data;
    bool valid;
};
} // namespace asc
```

## 约束说明

- T仅可为int、unsigned int、float、long long或unsigned long long。

## 调用示例

用换位的有效标记识别当前段的右边界。 一维启动，每块 32 个线程，块数按输入长度向上取整。

```cpp
#include <asc/warp>

__global__ void ForwardSlope(const float* input, float* output, unsigned n)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= n) {
        return;
    }
    const float value = input[i];
    const asc::warp_shuffle_result<float> source = asc::warp_shuffle_down(value, 1, asc::active_mask());
    output[i] = source.valid ? source.data - value : 0.0f;
}
```

**预期结果**　输入 {2, 5, 4} 时，输出 {3, -1, 0}。

## 关联API

- [本头文件的接口列表](asc_warp.md)
