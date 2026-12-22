# asc::std::invoke_r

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

头文件路径为：`<asc/std/functional>`。

`asc::std::invoke_r`按标准INVOKE规则调用并转换为指定结果类型。

标准语义参考：[cppreference `functional`](https://en.cppreference.com/w/cpp/header/functional)。

## 函数原型

```cpp
namespace asc::std {
template<class Ret, class Fn, class ...Args> constexpr Ret invoke_r(Fn&& function, Args&&... arguments) noexcept(is_nothrow_invocable_r_v<Ret, Fn, Args...>);
} // namespace asc::std
```

## 参数说明

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `Ret` | 要求转换到的调用结果类型；为void时只执行调用并丢弃其返回值。 |
| `Fn` | 被调用的函数、函数指针、成员指针或函数对象类型。 |
| `Args` | 传递给构造函数或可调用对象的实参类型列表。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `function` | 输入/输出 | 提供“按标准INVOKE规则调用并转换为指定结果类型”使用的对象引用；被引用对象须在调用期间有效。 |
| `arguments` | 输入/输出 | 转发给对象构造或函数调用的实参列表。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `Ret` | 返回函数对象按所选实参调用得到的结果。 |

## 约束说明

- 支持标准可调用对象和成员指针形式。
- 若 `Ret` 是引用，调用结果也须是引用，且须能直接绑定到原对象或其基类子对象。按值返回或经转换生成临时对象的结果不能用作引用返回值。调用者须保证所引用对象的生命周期。
- invoke_r为C++23回移提供的接口。

## 调用示例

### SIMT 编程：通过成员函数做零点校正

描述符保存量化零点。通过成员指针调用校正函数，将当前记录的零点从采样值中扣除。

```cpp
#include <asc/std/functional>

namespace functional_invoke_r {
struct Calibration {
    int zero;
    CANN_ASC_STL_API int center(int x) const noexcept { return x - zero; }
};

CANN_ASC_STL_API int apply(int x, int y)
{
    const Calibration channel{y};
    return asc::std::invoke_r<int>(&Calibration::center, channel, x);
}
}

__global__ void apply_invoke_r(const int* input, const int* parameter, int* output, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i < count) {
        output[i] = functional_invoke_r::apply(input[i], parameter[i]);
    }
}
```

## 关联API

- [本头文件的接口列表](asc_std_functional.md)
