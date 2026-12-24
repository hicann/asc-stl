# asc::sincos（UB 重载）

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

逐元素计算正弦和余弦（输入以弧度计）。分别写入 sine 和 cosine。UB 重载由 `asc_vf_call` 启动 SIMT 线程，计算使用 `sinf / cosf`。

通过实验入口使用：将 `experimental/include` 放在 `include` 之前。

## 函数原型

```cpp
template<class T>
void sincos(asc::std::span<__ubuf__ T> sine,
    asc::std::span<__ubuf__ T> cosine,
    asc::std::span<__ubuf__ const T> src,
    asc::std::span<__ubuf__ asc::std::byte> work) noexcept;
```

## 参数说明

| 参数 | 说明 |
| --- | --- |
| `T` | UB 输入元素类型，支持 `float` 和原生 `half`。 |
| `src` | 输入角度，单位为弧度。 |
| `sine` | 输出视图，位置 i 接收 `sin(src[i])`。 |
| `cosine` | 输出视图，位置 i 接收 `cos(src[i])`。 |
| `work` | 保留的 UB 字节工作区。本实现可传 `{}`。 |

## 返回值说明

UB 重载返回 `void`，结果写入输出视图。调用方须在 950 AIV 上传入等长的输入和输出，非空视图的起始地址均须按 32 字节对齐。视图均为空时跳过计算。定义 `asc_stl_lib_enable_device_assertions` 时，违反先决条件会终止执行。默认关闭检查。

## 约束说明

UB 重载在 950 AIV 上使用 SIMT 线程逐元素计算，`half` 输入先转为 `float`。输入和输出均须指向可访问的 UB 存储区。正弦先写回，余弦随后读取输入。请为输入和两个输出提供互不重叠的缓冲区。

启用设备检查时，写入前检查三段地址范围，部分重叠也违反约定。

## 调用示例

```cpp
#include <asc/cmath>

#if defined(__NPU_ARCH__) && __NPU_ARCH__ == 3510
__aicore__ inline void apply_sincos(__ubuf__ float* dst,
    __ubuf__ float* cosine,
    __ubuf__ const float* x,
    unsigned count)
{
    asc::sincos<float>({dst, count}, {cosine, count}, {x, count}, {});
}
#endif
```

## 关联API

- [本头文件的接口列表](asc_cmath.md)
- [使用指南](../../../../guide/experimental/cmath.md)
- [asc::sincos](sincos.md)
