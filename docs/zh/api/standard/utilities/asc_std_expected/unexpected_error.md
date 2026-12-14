# asc::std::unexpected::error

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

`asc::std::unexpected::error`返回错误状态中保存的错误对象引用。

标准语义参考：[cppreference `expected`](https://en.cppreference.com/w/cpp/header/expected)。

## 函数原型

所属类型：[`asc::std::unexpected`](unexpected.md)。

```cpp
// asc::std::unexpected 类内的声明节选；模板形参和其他成员由所属类提供。
constexpr const Error& error() const& noexcept;
```

## 参数说明

无参数。

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `const Error &` | 返回错误状态中保存的错误对象引用。 |

## 约束说明

- Error须为无cv的非数组对象类型且不是unexpected特化；每个构造、访问或交换操作还须满足本页原型的要求。

## 调用示例

### SIMT · 从错误载荷中提取诊断字段

非负输入为可用分块编号，负数表示编号无效。输出为示例中选取的值或诊断记录。 一维网格每线程处理一条。输入 `[[0],[4],[-1]]` 得到 `[[0],[0],[6]]`。

```cpp
#include <asc/std/expected>
#include <asc/std/cstddef>

__global__ void tile_expected_unexpected_error(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int raw = input[i];
    if (raw >= 0) {
        output[i] = 0;
        return;
    }
    struct Diagnostic { int code; };
    const asc::std::unexpected<Diagnostic> failure(Diagnostic{6});
    output[i] = failure.error().code;
}
```

## 关联API

- [`asc::std::unexpected`](unexpected.md)
- [本头文件的接口列表](asc_std_expected.md)
