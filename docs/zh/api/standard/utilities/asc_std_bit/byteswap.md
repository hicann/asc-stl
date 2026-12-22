# asc::std::byteswap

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

头文件路径为：`<asc/std/bit>`。

`asc::std::byteswap`按字节逆序重排整数的对象表示。

标准语义参考：[cppreference `bit`](https://en.cppreference.com/w/cpp/header/bit)。

## 函数原型

```cpp
namespace asc::std {
template<class Integer, enable_if_t<__byteswap_allowed<remove_cv_t<Integer>>::value, int> = 0>
[[nodiscard]] constexpr Integer byteswap(Integer value) noexcept;
} // namespace asc::std
```

## 参数说明

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `Integer` | 整数类型（有符号或无符号均可）。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入 | 待按字节逆序重排的整数值；仅重排对象表示的字节顺序，不改变各位数值。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `Integer` | 返回各字节逆序后的整数值。 |

## 约束说明

仅当去除 cv 限定后的 `Integer` 是除 `bool` 以外的整数类型时，该函数才参与重载决议。函数按字节反转，与机器采用大端还是小端无关；一个字节的输入保持原值。

## 调用示例

### SIMT 编程：反转整型样本的字节顺序

转换数据文件中每个整型样本的字节顺序时，一个线程负责一个样本，输入与输出的元素类型相同。以 16 位无符号样本为例，`[0x1234, 0x00ff]` 转为 `[0x3412, 0xff00]`。同一模板还可用于 32 位、64 位和有符号样本；单字节样本保持原值。

按一维网格启动至少 `count` 个线程。输入、输出使用独立缓冲区，超出任务数的线程直接返回。

```cpp
#include <asc/std/bit>
#include <asc/std/cstddef>

template <class Word>
__global__ void reverse_sample_bytes(const Word* samples, Word* reversed, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    reversed[i] = asc::std::byteswap(samples[i]);
}
```

## 关联API

- [本头文件的接口列表](asc_std_bit.md)
