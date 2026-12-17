# `asc::wait_memory`

## 产品支持情况

昇腾 950PR / 950DT，AIV 控制侧或原型标注的 VF 上下文。

## 功能说明

等待指定地址空间的内存访问完成，Space 可以是 global 或 unified_buffer。

头文件 `<asc/memory>`。实验接口要求将 `experimental/include` 放在 `include` 之前。

## 声明

```cpp
template <memory_space Space,
    asc::std::enable_if_t<Space == memory_space::global || Space == memory_space::unified_buffer, int> = 0>
__aicore__ void wait_memory() noexcept;
```

## 参数说明

无。

## 返回值说明

通过可写参数或内存产生效果，返回类型为 void。

## 约束说明

`gather` 在 AIV 控制段执行 `dst[i] = src[indices[i]]`，`scatter` 执行 `dst[indices[i]] = src[i]`。传入动态长度 UB 视图及整数索引。目标或源的可用元素数不足时返回 `insufficient_storage`；下标越界或 `scatter` 写入重复位置时返回 `invalid_argument`。这些错误发生时目标保持原值。成功返回的 `status` 满足 `success()`。用 `wait_memory<asc::memory_space::global>()` 或 `wait_memory<asc::memory_space::unified_buffer>()` 等待相应空间的访存完成。

## 调用示例

```cpp
#include <asc/memory>

#if defined(__NPU_ARCH__)
__aicore__ inline void finish_ub_writes()
{
    asc::wait_memory<asc::memory_space::unified_buffer>();
}
#endif
```

## 关联 API

- [头文件声明](../../../../../../../../experimental/include/asc/__memory/ordering.h)
- [Tensor 视图与 UB 索引访存](../indexed.md)
