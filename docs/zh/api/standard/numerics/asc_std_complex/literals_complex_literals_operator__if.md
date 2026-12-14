# asc::std::literals::complex_literals::operator""if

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

头文件路径为：`<asc/std/complex>`。

`operator""if`以纯虚数字面量构造`complex<float>`，等价于`complex<float>{0.0f, static_cast<float>(arg)}`。

标准语义参考：[cppreference `complex`](https://en.cppreference.com/w/cpp/header/complex)。

## 函数原型

### 原型1

```cpp
// 位于asc::std::literals::complex_literals内联命名空间。
[[nodiscard]] constexpr asc::std::complex<float> operator""if(long double arg) noexcept;
```

该原型适用于`C++17+`，可用位置为Host。

### 原型2

```cpp
// 位于asc::std::literals::complex_literals内联命名空间。
[[nodiscard]] constexpr asc::std::complex<float> operator""if(unsigned long long arg) noexcept;
```

该原型适用于`C++17+`，可用位置为Host。

## 参数说明

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `arg` | 输入 | 控制本次操作的标量值；有效取值由声明和约束说明共同确定。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `asc::std::complex<float>` | 实部为0、虚部为字面量数值的float复数。 |

## 约束说明

- 虚部取字面量数值转换到float的结果，实部为零。
- 整数字面量先转换为float再作为虚部，实部为零。

## 调用示例

### Host 编程：生成四分之一圈相位参考

Host 侧用纯虚数字面量生成单位旋转因子。将 3+4i 左旋四分之一圈，结果为 −4+3i。

```cpp
#include <asc/std/complex>

bool verify_example()
{
    using asc::std::literals::complex_literals::operator""if;
    const asc::std::complex<float> samples[] = {{3.0f, 4.0f}, {0.0f, 2.0f}};
    asc::std::complex<float> rotated[2];
    for (unsigned i = 0; i < 2; ++i) {
        rotated[i] = samples[i] * 1.0if;
    }
    return rotated[0] == asc::std::complex<float>(-4.0f, 3.0f)
        && rotated[1] == asc::std::complex<float>(-2.0f);
}
```

## 关联API

- [本头文件的接口列表](asc_std_complex.md)
