# asc::std::lldiv_t::quot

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

头文件路径为：`<asc/std/cstdlib>`。

`asc::std::lldiv_t::quot`保存整数除法结果的商。

标准语义参考：[cppreference `cstdlib`](https://en.cppreference.com/w/cpp/header/cstdlib)。

## 声明

所属类型：[`asc::std::lldiv_t`](lldiv_t.md)。

```cpp
long long quot;
```

## 约束说明

成员按名称访问。quot 是向零取整的商。

## 调用示例

`out` 指向全局内存，可写入 3 个 `int`。函数接收两个 long long，返回 lldiv_t 对象，成员 quot 与 rem 都是 long long。商向零取整。被除数与除数异号时商为负，两者同为负时商为正。被除数为零时商为零。预期写入 `[-2, 2, 0]`。

```cpp
#include <asc/std/cstdlib>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_cstdlib_lldiv_t_quot(__gm__ int* out)
{
    const s::lldiv_t r0 = s::lldiv(7LL, -3LL);
    const s::lldiv_t r1 = s::lldiv(-7LL, -3LL);
    const s::lldiv_t r2 = s::lldiv(0LL, 3LL);
    out[0] = static_cast<int>(r0.quot);
    out[1] = static_cast<int>(r1.quot);
    out[2] = static_cast<int>(r2.quot);
}
```

## 关联API

- [`asc::std::lldiv_t`](lldiv_t.md)
- [本头文件的接口列表](asc_std_cstdlib.md)
