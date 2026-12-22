# asc::std::expected::transform_error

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

`asc::std::expected::transform_error`在保存错误时变换错误对象，并保留成功值。

标准语义参考：[cppreference `expected`](https://en.cppreference.com/w/cpp/header/expected)。

## 函数原型

以下位于`expected<Value, Error>`类内。返回类型由function的调用结果及本操作的值/错误传播规则决定。

```cpp
template<class Fun>
constexpr auto transform_error(Fun&& function) &;
```

```cpp
template<class Fun>
constexpr auto transform_error(Fun&& function) const&;
```

```cpp
template<class Fun>
constexpr auto transform_error(Fun&& function) &&;
```

```cpp
template<class Fun>
constexpr auto transform_error(Fun&& function) const&&;
```

## 参数说明

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `Fun` | 接受相应cv/ref限定的错误的可调用对象类型；变换后的错误类型包装为expected。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `function` | 输入/输出 | 仅当对象处于错误态时以该错误调用；按本对象的&、const&、&&或const&&形态传递实参。 |

## 返回值说明

返回一个expected状态对象：调用分支使用变换后的错误类型包装为expected；未调用分支传播原来的成功值。左值形式从相应左值传播，右值形式可以移动；返回类型由可调用结果及对应状态类型确定。

## 约束说明

- 回调可以是成员函数指针。新的错误类型为回调返回类型去掉顶层 cv 限定后的类型，须为有效的非引用对象类型。未调用回调时，按当前对象的 cv 和引用限定传播另一分支。
- 仅有Fun这一个成员模板参数；调用方不提供额外的成功值或错误模板参数。可调用结果和未调用分支的状态须满足构造及类型匹配要求。

- 支持所有cv/ref限定形式。
- Device侧可调用对象及结果构造必须不抛出异常。

## 调用示例

### SIMT · 映射到算子状态码

将局部错误号加 100 映射到算子状态表。成功记录输出原始长度。 一维网格每线程处理一条。输入 `[[0],[4],[-1]]` 得到 `[[0],[4],[-102]]`。

```cpp
#include <asc/std/expected>
#include <asc/std/cstddef>

__global__ void tile_expected_transform_error(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int raw = input[i];
    using Extent = asc::std::expected<int, unsigned>;
    const Extent extent = raw >= 0 ? Extent(raw) : Extent(asc::std::unexpect, 2u);
    const auto mapped = extent.transform_error([](unsigned error) { return 100u + error; });
    output[i] = mapped ? *mapped : -static_cast<int>(mapped.error());
}
```

## 关联API

- [`asc::std::expected`](expected.md)
- [本头文件的接口列表](asc_std_expected.md)
