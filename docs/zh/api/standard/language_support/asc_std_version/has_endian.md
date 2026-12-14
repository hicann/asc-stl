# CANN_ASC_STL_HAS_ENDIAN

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

包含 `<asc/std/version>` 后，检查 `CANN_ASC_STL_HAS_ENDIAN` 可以判断当前配置能否用 `endian` 查询字节顺序。

## 声明

这是一个无参数的整型宏。从 C++17 起可在 `#if` 中直接写宏名。

## 约束说明

本版本在 C++17 和 C++20 下均将该宏定义为 1。

## 调用示例

将 16 位标签的最低有效字节写入协议头。根据 native 端序选择对象表示中的位置，后备路径使用掩码。 输入 [4660, 8961]，输出 [52, 1]。

```cpp
#include <asc/std/version>
#include <asc/std/cstddef>
#if CANN_ASC_STL_HAS_ENDIAN
#include <asc/std/bit>
#endif

__global__ void select_has_endian(const int* input, int* output, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    const unsigned short tag = static_cast<unsigned short>(input[row]);
#if CANN_ASC_STL_HAS_ENDIAN
    const auto* bytes = reinterpret_cast<const unsigned char*>(&tag);
    output[row] = asc::std::endian::native == asc::std::endian::little ? bytes[0] : bytes[1];
#else
    output[row] = tag & 255u;
#endif
}
```

## 关联API

- [语言模式与兼容性](../../../../guide/cpp_compatibility.md)
- [本头文件的接口列表](asc_std_version.md)
