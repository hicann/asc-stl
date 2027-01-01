# asc::std::expected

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

`asc::std::expected`在成功值与错误值之间保存一个活动状态。

标准语义参考：[cppreference `expected`](https://en.cppreference.com/w/cpp/header/expected)。

## 声明

```cpp
namespace asc::std {
template<class Value, class Error> class expected;
} // namespace asc::std
```

## 约束说明

- 复制构造要求值类型和错误类型均可复制构造。复制赋值还要求两者均可复制赋值，且至少一方的移动构造不会抛出异常。两者的复制构造都平凡时，包装类型的复制构造也平凡。若两者的复制赋值和析构也平凡，可用的复制赋值也平凡。
- T必须为非void类型，E必须为对象类型。
- 设备侧使用的操作不得抛出异常。开启异常的纯 Host 可用 [`value()`](expected_value.md) 读取成功值。失败时 [`bad_expected_access<Error>`](bad_expected_access.md) 保存错误对象。
- 提供构造、赋值、emplace和swap。

## 调用示例

### SIMT · 发布长度或校验错误

非负长度有效。编码失败时保留错误码 2，输出将错误码取负以便区分。 一维网格每线程处理一条。输入 `[[0],[4],[-1]]` 得到 `[[0],[4],[-2]]`。

```cpp
#include <asc/std/expected>
#include <asc/std/cstddef>

__global__ void tile_expected_(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int raw = input[i];
    using Extent = asc::std::expected<int, unsigned>;
    const Extent extent = raw >= 0 ? Extent(raw) : Extent(asc::std::unexpect, 2u);
    output[i] = extent ? *extent : -static_cast<int>(extent.error());
}
```

## 关联API

- [本头文件的接口列表](asc_std_expected.md)
