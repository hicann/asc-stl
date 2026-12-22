# asc::std::expected::and_then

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

`asc::std::expected::and_then`在保存有效值时调用函数，并传播其返回的状态对象。

标准语义参考：[cppreference `expected`](https://en.cppreference.com/w/cpp/header/expected)。

## 函数原型

以下位于`expected<Value, Error>`类内。返回类型由function的调用结果及本操作的值/错误传播规则决定。

```cpp
template<class Fun>
constexpr auto and_then(Fun&& function) &;
```

```cpp
template<class Fun>
constexpr auto and_then(Fun&& function) const&;
```

```cpp
template<class Fun>
constexpr auto and_then(Fun&& function) &&;
```

```cpp
template<class Fun>
constexpr auto and_then(Fun&& function) const&&;
```

## 参数说明

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `Fun` | 接受相应cv/ref限定的成功值的可调用对象类型；函数返回的expected作为结果。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `function` | 输入/输出 | 仅当对象处于成功态时以该成功值调用；按本对象的&、const&、&&或const&&形态传递实参。 |

## 返回值说明

返回一个expected状态对象：调用分支使用函数返回的expected作为结果；未调用分支传播原来的错误。左值形式从相应左值传播，右值形式可以移动；返回类型由可调用结果及对应状态类型确定。

## 约束说明

- 回调结果去掉引用和顶层 cv 限定后必须是非 void 的 `expected` 特化，其错误类型必须与 `Error` 完全相同。未调用回调时，按当前对象的 cv 和引用限定传播原错误。
- 仅有Fun这一个成员模板参数；调用方不提供额外的成功值或错误模板参数。可调用结果和未调用分支的状态须满足构造及类型匹配要求。

- 所属expected<Value, Error>要求有效的非void值类型和错误对象类型；当前操作还须满足本页原型、参数和状态要求。对成功值或错误值的传播分别受相应cv/ref形式的可调用、可构造条件约束。

## 调用示例

### SIMT · 串联长度校验和字节换算

仅成功时将最多 64 个元素换算为字节。非法原始长度直接保留原有错误。 一维网格每线程处理一条。输入 `[[0],[4],[-1]]` 得到 `[[0],[16],[-2]]`。

```cpp
#include <asc/std/expected>
#include <asc/std/cstddef>

__global__ void tile_expected_and_then(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int raw = input[i];
    using Extent = asc::std::expected<int, unsigned>;
    const Extent extent = raw >= 0 ? Extent(raw) : Extent(asc::std::unexpect, 2u);
    const auto bytes = extent.and_then([](int n) {
        return n <= 64 ? Extent(n * 4) : Extent(asc::std::unexpect, 3u);
    });
    output[i] = bytes ? *bytes : -static_cast<int>(bytes.error());
}
```

## 关联API

- [`asc::std::expected`](expected.md)
- [本头文件的接口列表](asc_std_expected.md)
