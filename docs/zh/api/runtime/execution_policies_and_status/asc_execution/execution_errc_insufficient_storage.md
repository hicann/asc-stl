# asc::execution_errc::insufficient_storage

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

头文件为 `<asc/execution>`。`asc::execution_errc::insufficient_storage` 的值为 2。调用方提供的输出或临时存储容量不足。

## 声明

所属枚举为 [`asc::execution_errc`](execution_errc.md)。

```cpp
constexpr auto value = asc::execution_errc::insufficient_storage;
```

## 约束说明

可在 Host 和 Device 代码中使用。默认构造的状态表示成功。只有 `code() == execution_errc::backend_error` 时才保留底层错误码，其他类别的 `native_code()` 均为 0。

## 调用示例

### Host

在编译期检查该枚举值的数值，并确认它与其余原有类别不同。

```cpp
#include <asc/execution>

constexpr auto value = asc::execution_errc::insufficient_storage;
static_assert(value != asc::execution_errc::success, "documented states are distinct");
static_assert(value != asc::execution_errc::invalid_argument, "documented states are distinct");
static_assert(value != asc::execution_errc::backend_error, "documented states are distinct");
static_assert(static_cast<int>(value) == 2);
```

### Device

用 1 个 AIV 块启动，`out` 应为 `{1, 0}`。

```cpp
#include <asc/execution>

__global__ __vector__ void check_insufficient_storage(__gm__ unsigned* out)
{
#if defined(__NPU_ARCH__)
    constexpr asc::execution_status s{asc::execution_errc::insufficient_storage};
    out[0] = s.code() == asc::execution_errc::insufficient_storage;
    out[1] = s.native_code();
#endif
}
```

## 关联API

- [asc::execution_errc](execution_errc.md)
- [asc::execution_status](execution_status.md)
- [本头文件的接口列表](asc_execution.md)
