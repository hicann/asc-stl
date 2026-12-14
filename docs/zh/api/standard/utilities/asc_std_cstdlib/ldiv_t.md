# asc::std::ldiv_t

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

头文件路径为：`<asc/std/cstdlib>`。

`asc::std::ldiv_t`保存`long`除法的商与余数。

标准语义参考：[cppreference `cstdlib`](https://en.cppreference.com/w/cpp/header/cstdlib)。

## 声明

```cpp
namespace asc::std {
struct ldiv_t {
    long quot;
    long rem;
};
} // namespace asc::std
```

## 约束说明

以上展示库自行定义结果结构时的两个成员。在有系统 C 库的配置中，此类型可能直接引用系统类型。通过名称访问成员，避免依赖字段排列。

## 调用示例

### SIMT · 定位定长特征记录中的字节

每条记录 12 字节。把字节偏移拆成记录号与记录内偏移，保留二者供后续解码。一维网格每线程处理一项。对输入 `[0, 11, 12, 38]`，连续输出 `[0, 0, 0, 11, 1, 0, 3, 2]`。

```cpp
#include <asc/std/cstdlib>
#include <asc/std/cstddef>

__global__ void record_locations(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const long position = input[i];
    const asc::std::ldiv_t location = asc::std::ldiv(position, 12L);
    output[2 * i] = static_cast<int>(location.quot);
    output[2 * i + 1] = static_cast<int>(location.rem);
}
```

## 关联API

- [本头文件的接口列表](asc_std_cstdlib.md)
