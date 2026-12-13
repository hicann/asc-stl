# asc::warp_shuffle_result::data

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

`data` 的类型与输入值相同。`valid` 为真时，该成员保存源线程提供的值。

## 声明

```cpp
T asc::warp_shuffle_result<T>::data;
```

## 约束说明

- T仅可为int、unsigned int、float、long long或unsigned long long。

## 调用示例

```cpp
#include <asc/warp>

__global__ void example(unsigned int* output)
{
    const unsigned int lane = asc::lane_id();
    const asc::warp_shuffle_result<unsigned int> result = asc::warp_shuffle_idx<32>(lane, 0, asc::lane_mask::all());
    output[lane] = result.valid && result.data == 0;
}
```

**预期结果**　用 1 个块、32 个线程启动，输出的 32 个 unsigned 均为 1。

## 关联API

- [本头文件的接口列表](asc_warp.md)
