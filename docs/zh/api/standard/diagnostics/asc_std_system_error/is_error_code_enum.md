# asc::std::is_error_code_enum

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

头文件路径为：`<asc/std/system_error>`。

检查类型 `T` 是否登记为错误码枚举。默认模板的结果是 `false`，本头文件没有为 `errc` 提供错误码特化。

标准语义参考：[cppreference `system_error`](https://en.cppreference.com/w/cpp/header/system_error)。

## 声明

```cpp
namespace asc::std {
template<class T> struct is_error_code_enum : false_type {};
} // namespace asc::std
```

## 约束说明

模板参数 `T` 是类型，不需要传入枚举值。 以 `Trait` 表示实例化后的类。`Trait::value_type` 是 `bool`，`Trait::type` 是所继承的 `true_type` 或 `false_type`。三种读法 `Trait::value`、`Trait{}()` 和 `static_cast<bool>(Trait{})` 给出相同的结果。

## 调用示例

### SIMT 编程 · 汇总采样算子的错误码

算子把每个采样点的处理结果存为自定义枚举 `SampleCode`，其中零表示成功。为这个自有类型特化 `is_error_code_enum` 后，通用 Kernel 可在编译时约束输入类型。该登记仅影响类型查询。每个线程将一个采样错误码转换成失败标记。

```cpp
#include <asc/std/cstddef>
#include <asc/std/system_error>

enum class SampleCode : int { ok = 0, index_outside = 1, missing_channel = 2 };

namespace asc::std {
template<>
struct is_error_code_enum<SampleCode> : true_type {};
}

template<class Code>
__global__ void mark_failed_samples(const Code* codes, unsigned* failed, unsigned count)
{
    static_assert(asc::std::is_error_code_enum<Code>::value, "expected a registered error code");
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    failed[i] = static_cast<int>(codes[i]) != 0;
}
```

以 `SampleCode` 实例化，一维网格覆盖 `count` 个点；两个缓冲区各有 `count` 项。输入 `[ok, index_outside, missing_channel]` 得到 `[0, 1, 1]`。此接口约定零为成功；特征类本身不规定错误码的取值。

## 关联API

- [本头文件的接口列表](asc_std_system_error.md)
