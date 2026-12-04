# asc::std::launder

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

头文件路径为：`<asc/std/new>`。单独包含`<asc/std/memory>`不提供此函数。

`asc::std::launder`在对象生命周期转换后取得可用于访问新对象的指针。

标准语义参考：[cppreference `launder`](https://en.cppreference.com/w/cpp/utility/launder)。

## 函数原型

```cpp
namespace asc::std {
template<class T> constexpr T* launder(T* pointer) noexcept;
}
```

从C++17起提供此单一模板，可用于Host、AI Core SIMD编程和AI Core SIMT编程的相应指针域。

## 参数说明

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `T` | 指针指向的对象类型，可带 `const` 或 `volatile`。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `pointer` | 输入 | 一个 `T*`。其地址上必须已有类型与 `T` 相同（可有不同的 `const` 或 `volatile` 限定）且仍在生存期内的对象。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `T*` | 指向相同存储地址中当前存活对象的指针。 |

## 约束说明

- 调用前须在给定地址已存在类型相容的存活对象，并满足存储可达性条件；本函数不分配存储、不开始对象生命周期。
- 返回指针的使用期受当前对象和底层存储的生命周期限制；销毁对象后不得再用它访问。
- 头文件及指针的执行位置和地址空间须匹配；此调用不进行GM/UB地址空间转换。

传入指针所指的活对象可以带 const 或 volatile 限定；T 必须是对象类型。不能传入空指针、void 指针或函数指针，也不能借此获取原指针无法到达的存储。

## 调用示例

`out` 指向可容纳 4 个 `int` 的全局内存。在同一地址依次构造值为 3 和 7 的 record；构造第二个对象后，将原地址以 record* 和 const record* 分别传入。返回值保留所指类型的 const 属性，都可以读取新对象的 7。同时检查 volatile 和 const volatile 指针仍指向同一对象。预期写入 `[3, 1, 7, 7]`。

```cpp
#include <asc/std/new>
#include <asc/std/type_traits>

namespace s = asc::std;
struct record { const int value; };

extern "C" __global__ __vector__ void example_new_launder(__gm__ int* out)
{
    alignas(record) unsigned char storage[sizeof(record)];
    void* address = static_cast<void*>(storage);
    record* old = ::new (address) record{3};
    const record* read = old;
    out[0] = old->value;
    old->~record();
    record* live = ::new (address) record{7};
    record* updated = s::launder(old);
    const record* updated_read = s::launder(read);
    static_assert(s::is_same_v<decltype(s::launder(read)), const record*>);
    volatile record* observed = old;
    const volatile record* observed_read = old;
    out[1] = updated == live && updated_read == live
        && s::launder(observed) == live && s::launder(observed_read) == live;
    out[2] = updated->value;
    out[3] = updated_read->value;
    live->~record();
}
```

## 关联API

- [本头文件的接口列表](asc_std_new.md)
