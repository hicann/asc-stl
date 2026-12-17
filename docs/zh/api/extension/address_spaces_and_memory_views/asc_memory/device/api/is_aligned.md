# `asc::is_aligned`

## 产品支持情况

C++17 / C++20。

## 功能说明

检查整数或指针地址是否为正对齐粒度的整数倍。

头文件 `<asc/memory>`。实验接口要求将 `experimental/include` 放在 `include` 之前。

## 声明

```cpp
template <class Integer,
    asc::std::enable_if_t<
        asc::std::is_integral_v<Integer> && !asc::std::is_same_v<Integer, bool> && sizeof(Integer) <= 8, int> = 0>
constexpr bool is_aligned(Integer value, Integer alignment) noexcept;

template <class T, asc::std::enable_if_t<!asc::std::is_function_v<T>, int> = 0>
constexpr bool is_aligned(T* pointer, asc::std::size_t alignment) noexcept;
```

## 参数说明

| 参数 | 含义 |
| --- | --- |
| `value` | 该位置的值，或用于广播、转换的标量。 |
| `alignment` | 正的对齐粒度，与被检查地址使用相同单位。 |
| `pointer` | 待查询或转换的指针或整数地址。 |

## 返回值说明

满足对齐时返回 true。alignment 为 0 或整数地址为负时返回 false。

## 约束说明

还原指针时，地址空间须与取出整数地址时一致。`is_aligned` 的对齐值为 0 时返回 `false`。整数重载的两个参数须为同一整数类型。

## 调用示例

```cpp
#include <asc/memory>

bool can_copy_block(const float* src, asc::std::size_t bytes)
{
    return asc::is_aligned(src, 32) && asc::is_aligned(bytes, asc::std::size_t{32});
}
```

## 关联 API

- [头文件声明](../../../../../../../../experimental/include/asc/__memory/address_space.h)
- [地址空间、对齐与临时存储](../address.md)
