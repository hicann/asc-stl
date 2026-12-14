# asc::std::terminate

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

头文件路径为：`<asc/std/exception>`。

`asc::std::terminate`终止当前执行且不会返回。Host 调用当前安装的终止处理函数。Kernel 调用时会触发设备故障。

标准语义参考：[cppreference `exception`](https://en.cppreference.com/w/cpp/header/exception)。

## 函数原型

```cpp
namespace asc::std {
[[noreturn]] void terminate() noexcept;
} // namespace asc::std
```

## 参数说明

无参数。

## 返回值说明

返回类型为 `void`。一旦进入此函数，控制流就停在终止路径，调用者后面的语句不会执行。

## 约束说明

- `[[noreturn]]` 表示调用者无法继续执行；`noexcept` 表示此函数不会向调用者抛出 C++ 异常。
- AI Core SIMD和AI Core SIMT编程中终止当前设备执行。设备故障的具体状态码不属于接口保证。

## 调用示例

### SIMT

每条描述符包含起点、长度和 4 个数据。起点或长度越界时，核在读取数据前调用 terminate()。起点 4 且长度 0 表示合法空块。每个线程处理一条描述符。(1,2,[10,20,30,40])、(4,0,[10,20,30,40])、(0,4,[1,2,3,4]) 返回 [50,0,10]。

```cpp
#include <asc/std/exception>
#include <asc/std/cstddef>

__global__ void sum_checked_tile(const int* input, int* output, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    const auto base = row * 6;
    const int begin = input[base];
    const int length = input[base + 1];
    if (begin < 0 || begin > 4 || length < 0 || length > 4 - begin) {
        asc::std::terminate();
    }
    int sum = 0;
    for (int j = 0; j < length; ++j) {
        sum += input[base + 2 + begin + j];
    }
    output[row] = sum;
}
```

### SIMD

每条描述符包含起点、长度和 4 个数据。起点或长度越界时，核在读取数据前调用 terminate()。起点 4 且长度 0 表示合法空块。每核校验一行，将片段和广播给 8 个消费分片。上述三条输入各输出 8 个 50、0、10。输出按 32 字节对齐。

```cpp
#include <asc/std/exception>
#include <asc/std/cstddef>
#include "c_api/asc_simd.h"

__simd_vf__ inline void fill_shards(__ubuf__ int* dest, int sum)
{
    unsigned lanes = 8;
    const vector_bool mask = asc_update_mask_b32(lanes);
    vector_int32_t values;
    asc_duplicate_scalar(values, sum, mask);
    asc_storealign(dest, values, mask);
}

__global__ __vector__ void publish_checked_tile(__gm__ int* input, __gm__ int* output, unsigned count)
{
    asc_init();
    const auto row = static_cast<asc::std::size_t>(block_idx);
    if (row >= count) {
        return;
    }
    const auto base = row * 6;
    const int begin = input[base];
    const int length = input[base + 1];
    if (begin < 0 || begin > 4 || length < 0 || length > 4 - begin) {
        asc::std::terminate();
    }
    int sum = 0;
    for (int j = 0; j < length; ++j) {
        sum += input[base + 2 + begin + j];
    }
    __ubuf__ int shards[8];
    fill_shards(shards, sum);
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 8 * row, shards, sizeof(shards));
    asc_sync();
}
```

### HOST

Host 打包固定容量为 4 的分块。合法宽度 0、2、4 转成 0、8、16 字节；若上游生成的宽度为 -1 或 5，当前进程进入已安装的终止处理程序。

```cpp
#include <asc/std/exception>

long long prepare_host_tile(int width)
{
    static_assert(noexcept(asc::std::terminate()));
    if (width < 0 || width > 4) {
        asc::std::terminate();
    }
    return static_cast<long long>(width) * sizeof(int);
}
```

## 关联API

- [本头文件的接口列表](asc_std_exception.md)
