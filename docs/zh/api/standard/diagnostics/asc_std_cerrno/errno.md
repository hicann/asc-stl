# errno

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

`<asc/std/cerrno>` 在 Host 上提供 `errno`。它可作为 `int` 变量读取和赋值。先按所调用函数的约定检查是否失败，再读取错误码。成功的调用可以保留旧值。

## 声明

Host通过公开头文件取得平台`<cerrno>`的errno宏；具体展开式由平台决定，ASC-STL不定义额外的errno地址获取函数。

```cpp
#include <asc/std/cerrno>
```

## 约束说明

- 仅可在Host使用errno状态；它由平台C库管理，通常为线程局部状态。
- Device仅提供EDOM、EILSEQ、ERANGE三个错误码常量，不提供errno对象。
- 只在具体C接口约定的失败条件成立时解释该错误码；需要区分旧错误时由调用方先清零。

## Host 调用示例

先保存本线程的错误码，将其清零并检查，再恢复原值。

```cpp
#include <asc/std/cerrno>

bool example()
{
    const int saved = errno;
    errno = 0;
    const bool cleared = errno == 0;
    errno = saved;
    return cleared;
}
```

## 调用示例

`out` 指向全局内存，可写入 1 个 `int`。设备端没有可读写的 errno 对象。这个 Kernel 在执行除法前检查除数，并通过调用方的状态槽返回 EDOM。预期写入 `[33]`。

```cpp
#include <asc/std/cerrno>

extern "C" __global__ __vector__ void example_cerrno_errno(__gm__ int* out)
{
    const int divisor = 0;
    out[0] = divisor == 0 ? EDOM : 0;
}
```

设备端尝试给 errno 赋值应当编译失败。

```cpp
#include <asc/std/cerrno>

extern "C" __global__ __vector__ void rejected_example_cerrno_errno(__gm__ int* out)
{
    errno = EDOM;
    out[0] = errno;
}
```

## 关联API

- [本头文件的接口列表](asc_std_cerrno.md)
