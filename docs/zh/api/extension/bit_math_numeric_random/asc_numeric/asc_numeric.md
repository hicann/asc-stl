# 头文件asc/numeric

[按名称查看每个 API 的原型、参数与示例](api_reference.md)

[实验入口、接口原型与使用场景](../../../../guide/experimental/numeric.md)

提供受检查的标量整数加减乘除和转换，提供可选结果和输出参数两种算术形式。

| API | 类型 | 语言 | 调用环境 |
| --- | --- | --- | --- |
| [asc::add_overflow](add_overflow.md) | 函数模板 | C++17 / C++20 | Host / SIMD / SIMT |
| [asc::sub_overflow](sub_overflow.md) | 函数模板 | C++17 / C++20 | Host / SIMD / SIMT |
| [asc::mul_overflow](mul_overflow.md) | 函数模板 | C++17 / C++20 | Host / SIMD / SIMT |
| [asc::div_overflow](div_overflow.md) | 函数模板 | C++17 / C++20 | Host / SIMD / SIMT |
| [asc::overflow_cast](overflow_cast.md) | 函数模板 | C++17 / C++20 | Host / SIMD / SIMT |

加、减、乘、除都可以直接返回 `asc::std::optional<T>`，也可以通过输出参数写回结果。收窄转换返回 `asc::std::optional<To>`。

**已有代码如何迁移**

将 `!r.failed` 改为 `r.has_value()`，并在成功分支用 `*r` 读取原来的 `r.value`。带输出参数的调用方式保持原有约定：失败返回 `true` 并写入零。

扩展层不再公开五个普通饱和接口、narrow和narrow_cast；检查转换使用overflow_cast，不检查的转换使用static_cast。普通整数饱和语义仍按标准层支持版本规划，本次不新增或承诺标准饱和实现。
