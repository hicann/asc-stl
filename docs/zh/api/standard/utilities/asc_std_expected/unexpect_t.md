# asc::std::unexpect_t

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

头文件路径为：`<asc/std/expected>`。

`asc::std::unexpect_t`标记以错误值原位构造expected的形式。

标准语义参考：[cppreference `expected`](https://en.cppreference.com/w/cpp/header/expected)。

## 声明

```cpp
namespace asc::std {
struct unexpect_t;
} // namespace asc::std
```

## 约束说明

- 该标记选择expected的错误原位构造，不包含值或错误存储，也没有Value/Error模板参数。

## 调用示例

### SIMT · 为错误构造选择标签重载

非负输入为可用分块编号，负数表示编号无效。输出为示例中选取的值或诊断记录。 一维网格每线程处理一条。输入 `[[0],[4],[-1]]` 得到 `[[0],[4],[-3]]`。

```cpp
#include <asc/std/expected>
#include <asc/std/cstddef>

__global__ void tile_expected_unexpect_t(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int raw = input[i];
    using Channel = asc::std::expected<int, int>;
    constexpr asc::std::unexpect_t failure = asc::std::unexpect;
    const Channel channel = raw >= 0 ? Channel(raw) : Channel(failure, 3);
    output[i] = channel ? *channel : -channel.error();
}
```

## 关联API

- [本头文件的接口列表](asc_std_expected.md)
