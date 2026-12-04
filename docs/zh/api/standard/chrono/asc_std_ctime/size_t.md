# asc::std::size_t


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

包含 <asc/std/ctime> 即可使用 size_t 表示对象占用的字节数，其类型与 sizeof 返回的无符号整数类型一致。

## 声明

```cpp
namespace asc::std {
#if defined(__CCE__) || defined(__NPU_COMPILER_INTERNAL_PURE_SIMT__)
using size_t = __SIZE_TYPE__;
#else
using ::size_t;
#endif
}
```

## 约束说明

Host 导入系统 <time.h> 中的类型。设备采用编译器的大小类型。计算秒数及纳秒时使用 timespec 的对应字段类型。

## 调用示例

`out` 指向可容纳 3 个 `int` 的全局内存。两个 timespec 的总字节数除以一个元素的字节数得到 2。前两项检查 sizeof 的返回类型和 size_t 的无符号属性。预期写入 `[1, 1, 2]`。

```cpp
#include <asc/std/ctime>
#include <asc/std/type_traits>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_ctime_size_t(__gm__ int* out)
{
    const s::timespec samples[2]{};
    const s::size_t bytes = sizeof(samples);
    out[0] = s::is_same_v<s::size_t, decltype(sizeof(samples))>;
    out[1] = s::is_unsigned_v<s::size_t>;
    out[2] = static_cast<int>(bytes / sizeof(samples[0]));
}
```

## 关联API

- [本头文件的接口列表](asc_std_ctime.md)
