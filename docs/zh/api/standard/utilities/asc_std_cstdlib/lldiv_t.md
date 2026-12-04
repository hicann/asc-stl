# asc::std::lldiv_t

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

`asc::std::lldiv_t`保存`long long`除法的商与余数。

标准语义参考：[cppreference `cstdlib`](https://en.cppreference.com/w/cpp/header/cstdlib)。

## 声明

```cpp
namespace asc::std {
struct lldiv_t {
    long long quot;
    long long rem;
};
} // namespace asc::std
```

## 约束说明

以上展示库自行定义结果结构时的两个成员。在有系统 C 库的配置中，此类型可能直接引用系统类型。通过名称访问成员，避免依赖字段排列。

## 调用示例

`out` 指向全局内存，可写入 4 个 `int`。函数接收两个 long long，返回 lldiv_t 对象，成员 quot 与 rem 都是 long long。long long 的 −7 除以 3 得到商 −2、余数 −1。被除数为 0 时两项都为 0。预期写入 `[-2, -1, 0, 0]`。

```cpp
#include <asc/std/cstdlib>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_cstdlib_lldiv_t(__gm__ int* out)
{
    const s::lldiv_t r0 = s::lldiv(-7LL, 3LL);
    const s::lldiv_t r1 = s::lldiv(0LL, 3LL);
    out[0] = static_cast<int>(r0.quot);
    out[1] = static_cast<int>(r0.rem);
    out[2] = static_cast<int>(r1.quot);
    out[3] = static_cast<int>(r1.rem);
}
```

## 关联API

- [本头文件的接口列表](asc_std_cstdlib.md)
