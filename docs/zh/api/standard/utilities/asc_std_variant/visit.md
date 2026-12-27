# asc::std::visit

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

`asc::std::visit`以活动备选项调用访问器并返回结果。未传入 `variant` 时，访问器以空实参列表调用一次。

标准语义参考：[cppreference `variant`](https://en.cppreference.com/w/cpp/header/variant)。

## 函数原型

以下为公开**调用形态摘要**；三参数以上的推导结果由各活动项组合调用结果的公共类型计算得到，省略其实现辅助类型。

```cpp
namespace asc::std {
template<class Visitor, class Variant>
constexpr decltype(auto) visit(Visitor&& visitor, Variant&& value);
}
```

```cpp
namespace asc::std {
template<class Visitor, class Left, class Right>
constexpr decltype(auto) visit(Visitor&& visitor, Left&& left, Right&& right);
}
```

```cpp
namespace asc::std {
template<class Visitor, class First, class Second, class... Rest, enable_if_t<(sizeof...(Rest) >= 1), int> = 0>
constexpr auto visit(Visitor&& visitor, First&& first, Second&& second, Rest&&... rest);
}
```

```cpp
namespace asc::std {
template<class Result, class Visitor, class... Variants>
constexpr Result visit(Visitor&& visitor, Variants&&... variants);
}
```

```cpp
namespace asc::std {
template<class Visitor>
constexpr invoke_result_t<Visitor> visit(Visitor&& visitor);
}
```

## 参数说明

### 原型1的参数

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `Visitor` | 访问器可调用体类型。 |
| `Variant` | 被访问的variant类型。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `visitor` | 输入 | 以当前活动备选项调用的访问器。 |
| `value` | 输入 | 被访问的variant。 |

### 原型2的参数

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `Visitor` | 访问器可调用体类型。 |
| `Left`、`Right` | 两个被访问的variant类型。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `visitor` | 输入 | 以两个variant的活动备选项组合调用的访问器。 |
| `left`、`right` | 输入 | 被访问的两个variant。 |

### 原型3的参数

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `Visitor` | 访问器可调用体类型。 |
| `First`、`Second`、`Rest...` | 三个及以上被访问的variant类型。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `visitor` | 输入 | 以各variant活动备选项组合调用的访问器。 |
| `first`、`second`、`rest...` | 输入 | 被访问的三个及以上variant。 |

### 原型4的参数

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `Result` | 指定的返回类型。C++20 引入此重载，ASC-STL 在 C++17 下也提供此重载。 |
| `Visitor` | 访问器可调用体类型。 |
| `Variants...` | 零个或多个被访问的 variant 类型。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `visitor` | 输入 | 接收每个活动备选项的访问器。 |
| `variants...` | 输入 | 零个或多个被访问的 variant。 |

### 原型5的参数

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `Visitor` | 可无参调用的访问器类型。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `visitor` | 输入 | 无参调用的访问器。 |

## 返回值说明

未传入 `variant` 时，`visit(visitor)` 保留调用结果的类型和值类别，包括引用和 `void`。`visit<Result>(visitor)` 将结果隐式转换为 `Result`，指定 `void` 时丢弃结果。

传入一个或多个 `variant` 时，默认入口保留访问器和各备选项的值类别，对所有调用结果求公共类型并按该类型返回。显式 `visit<Result>` 直接将每种组合的访问结果转换为 `Result`。指定 `void` 时丢弃结果。

## 约束说明

- 调用前所有被访问的`variant`都须有活动备选项；先检查`valueless_by_exception()`，不得访问无活动项的对象。

- 未传入 `variant` 时，访问器须能无参调用。传入 `variant` 时，访问器须能处理所有备选项组合。默认入口要求结果有公共类型。若 `Result` 为引用，访问器的每个返回值都须为引用，且所引用类型的指针能隐式转换为目标类型的指针。调用方须确保引用在使用期间有效。

- Device侧备选类型以及所选构造、赋值和交换操作必须不抛出异常。

## 调用示例

### SIMT · 统一消费两种参数类型

以整型或浮点型保存值。访问器以同一个返回类型写出两倍增益。 一维网格每线程处理一条。输入 `[[0,3],[1,3]]` 得到 `[[6],[3]]`。

```cpp
#include <asc/std/variant>
#include <asc/std/cstddef>

__global__ void tile_variant_visit(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const int* row = input + 2 * i;
    asc::std::variant<int, float> parameter(row[1]);
    if (row[0]) {
        parameter.emplace<1>(static_cast<float>(row[1]) * 0.5f);
    }
    output[i] = asc::std::visit([](auto x) { return static_cast<int>(x * 2); }, parameter);
}
```

## 关联API

- [本头文件的接口列表](asc_std_variant.md)
