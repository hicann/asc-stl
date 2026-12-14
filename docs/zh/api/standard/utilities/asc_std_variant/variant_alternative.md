# asc::std::variant_alternative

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

头文件路径为：`<asc/std/variant>`。

`asc::std::variant_alternative`取得variant指定索引处备选项的类型。

标准语义参考：[cppreference `variant`](https://en.cppreference.com/w/cpp/header/variant)。

## 声明

```cpp
namespace asc::std {
template<size_t Index, class T> struct variant_alternative;

template<size_t Index, class... Types>
struct variant_alternative<Index, variant<Types...>>;

template<size_t Index, class T> struct variant_alternative<Index, const T>;
template<size_t Index, class T> struct variant_alternative<Index, volatile T>;
template<size_t Index, class T> struct variant_alternative<Index, const volatile T>;
}
```

## 约束说明

- 主模板作用于一个variant类型；const、volatile和const volatile形式是该主模板的偏特化，不是另一个可变参数主模板。

- Device侧备选类型以及所选构造、赋值和交换操作必须不抛出异常。

## 调用示例

### SIMT · 按分支声明的类型计算半尺度

用第 1 个分支的类型完成浮点换算，再输出量化后的整数尺度。 一维网格每线程处理一条。输入 `[[2],[8]]` 得到 `[[1],[4]]`。

```cpp
#include <asc/std/variant>
#include <asc/std/cstddef>

__global__ void tile_variant_alternative(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int raw = input[i];
    using Parameter = asc::std::variant<int, float>;
    using Scale = typename asc::std::variant_alternative<1, Parameter>::type;
    const Scale scale = static_cast<Scale>(raw) * 0.5f;
    output[i] = static_cast<int>(scale);
}
```

## 关联API

- [本头文件的接口列表](asc_std_variant.md)
