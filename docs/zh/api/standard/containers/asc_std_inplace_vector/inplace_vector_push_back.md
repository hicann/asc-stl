# asc::std::inplace_vector::push_back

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

头文件为 `<asc/std/inplace_vector>`。

`asc::std::inplace_vector::push_back` 把一个元素复制或移动到末尾。

## 函数原型

所属类型为 [`inplace_vector<T, Capacity>`](inplace_vector.md)。下列声明位于类内。

### 原型1

```cpp
constexpr reference push_back(const T& value);
```

### 原型2

```cpp
constexpr reference push_back(T&& value);
```

## 参数说明

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入 | 原型 1 从常量左值复制，原型 2 从右值移动。 |

## 返回值说明

成功时返回新元素的引用 `T&`。

## 约束说明

- 从 C++17 起，仅在开启异常且能使用系统 `<stdexcept>` 的纯 Host 编译单元中提供。请勿定义 `asc_stl_lib_disable_exceptions`。freestanding 模式、AI Core SIMD、纯 SIMT 和毕昇混合编译单元均不提供此成员。
- 容量已满时抛出 `std::bad_alloc`，不构造新元素。复制或移动构造失败时，异常向上传播，容器长度不增加。移动操作决定右值实参的状态。
- 成功追加后，已有元素的引用和迭代器保持有效，原来的尾后迭代器失效。若要在容量不足时返回空结果，可以使用 `try_push_back`。

## 调用示例

保存两个分数，通过返回的引用修改第二个分数。第三次写入超过容量，原来的 7 和 10 均保留。

```cpp
#include <asc/std/inplace_vector>
#include <new>

int main()
{
    asc::std::inplace_vector<int, 2> scores;
    const int first = 7;
    scores.push_back(first);
    scores.push_back(9) += 1;
    try {
        scores.push_back(12);
    } catch (const std::bad_alloc&) {
        return scores.size() == 2 && scores[0] == 7 && scores[1] == 10 ? 0 : 1;
    }
    return 2;
}
```

## 关联API

- [`try_push_back`](inplace_vector_try_push_back.md)
- [`asc::std::inplace_vector`](inplace_vector.md)
- [本头文件的接口列表](asc_std_inplace_vector.md)
