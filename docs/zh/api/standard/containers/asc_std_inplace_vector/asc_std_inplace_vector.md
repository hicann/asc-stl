# 头文件asc/std/inplace_vector

提供容量固定、当前长度可变化的连续序列

## 使用方式

```cpp
#include <asc/std/inplace_vector>
```

## API列表

| API | 类型 | C++ 模式 | 可用位置 | 产品支持 |
| --- | --- | --- | --- | --- |
| [asc::std::erase](erase.md) | 函数模板 | C++17+ | Host、Device（设备端操作不得抛出） | Ascend 950 |
| [asc::std::erase_if](erase_if.md) | 函数模板 | C++17+ | Host、Device（设备端操作不得抛出） | Ascend 950 |
| [asc::std::inplace_vector](inplace_vector.md) | 类模板 | C++17+ | Host、Device（受检成员仅限开启异常的纯 Host） | Ascend 950 |
| [asc::std::inplace_vector::at](inplace_vector_at.md) | 成员函数 | C++17+ | Host（开启异常） | Ascend 950 |
| [asc::std::inplace_vector::back](inplace_vector_back.md) | 成员函数 | C++17+ | Host、Device（非抛出接口） | Ascend 950 |
| [asc::std::inplace_vector::begin](inplace_vector_begin.md) | 成员函数 | C++17+ | Host、Device（非抛出接口） | Ascend 950 |
| [asc::std::inplace_vector::capacity](inplace_vector_capacity.md) | 成员函数 | C++17+ | Host、Device（非抛出接口） | Ascend 950 |
| [asc::std::inplace_vector::cbegin](inplace_vector_cbegin.md) | 成员函数 | C++17+ | Host、Device（非抛出接口） | Ascend 950 |
| [asc::std::inplace_vector::cend](inplace_vector_cend.md) | 成员函数 | C++17+ | Host、Device（非抛出接口） | Ascend 950 |
| [asc::std::inplace_vector::clear](inplace_vector_clear.md) | 成员函数 | C++17+ | Host、Device（非抛出接口） | Ascend 950 |
| [asc::std::inplace_vector::const_iterator](inplace_vector_const_iterator.md) | 类型别名 | C++17+ | Host、Device（非抛出接口） | Ascend 950 |
| [asc::std::inplace_vector::const_pointer](inplace_vector_const_pointer.md) | 类型别名 | C++17+ | Host、Device（非抛出接口） | Ascend 950 |
| [asc::std::inplace_vector::const_reference](inplace_vector_const_reference.md) | 类型别名 | C++17+ | Host、Device（非抛出接口） | Ascend 950 |
| [asc::std::inplace_vector::const_reverse_iterator](inplace_vector_const_reverse_iterator.md) | 类型别名 | C++17+ | Host、Device（非抛出接口） | Ascend 950 |
| [asc::std::inplace_vector::crbegin](inplace_vector_crbegin.md) | 成员函数 | C++17+ | Host、Device（非抛出接口） | Ascend 950 |
| [asc::std::inplace_vector::crend](inplace_vector_crend.md) | 成员函数 | C++17+ | Host、Device（非抛出接口） | Ascend 950 |
| [asc::std::inplace_vector::data](inplace_vector_data.md) | 成员函数 | C++17+ | Host、Device（非抛出接口） | Ascend 950 |
| [asc::std::inplace_vector::difference_type](inplace_vector_difference_type.md) | 类型别名 | C++17+ | Host、Device（非抛出接口） | Ascend 950 |
| [asc::std::inplace_vector::emplace_back](inplace_vector_emplace_back.md) | 成员函数模板 | C++17+ | Host（开启异常） | Ascend 950 |
| [asc::std::inplace_vector::empty](inplace_vector_empty.md) | 成员函数 | C++17+ | Host、Device（非抛出接口） | Ascend 950 |
| [asc::std::inplace_vector::end](inplace_vector_end.md) | 成员函数 | C++17+ | Host、Device（非抛出接口） | Ascend 950 |
| [asc::std::inplace_vector::erase](inplace_vector_erase.md) | 成员函数 | C++17+ | Host、Device（非抛出接口） | Ascend 950 |
| [asc::std::inplace_vector::erase_if](inplace_vector_erase_if.md) | 成员函数 | C++17+ | Host、Device（非抛出接口） | Ascend 950 |
| [asc::std::inplace_vector::front](inplace_vector_front.md) | 成员函数 | C++17+ | Host、Device（非抛出接口） | Ascend 950 |
| [asc::std::inplace_vector::inplace_vector](inplace_vector_inplace_vector.md) | 构造函数 | C++17+ | Host、Device（非抛出接口） | Ascend 950 |
| [asc::std::inplace_vector::insert](inplace_vector_insert.md) | 成员函数及模板 | C++17+ | Host（开启异常） | Ascend 950 |
| [asc::std::inplace_vector::iterator](inplace_vector_iterator.md) | 类型别名 | C++17+ | Host、Device（非抛出接口） | Ascend 950 |
| [asc::std::inplace_vector::max_size](inplace_vector_max_size.md) | 成员函数 | C++17+ | Host、Device（非抛出接口） | Ascend 950 |
| [asc::std::inplace_vector::`operator=`](inplace_vector_operator_assign.md) | 成员函数 | C++17+ | Host、Device（非抛出接口） | Ascend 950 |
| [asc::std::inplace_vector::operator\[\]](inplace_vector_operator_subscript.md) | 成员函数 | C++17+ | Host、Device（非抛出接口） | Ascend 950 |
| [asc::std::inplace_vector::pointer](inplace_vector_pointer.md) | 类型别名 | C++17+ | Host、Device（非抛出接口） | Ascend 950 |
| [asc::std::inplace_vector::pop_back](inplace_vector_pop_back.md) | 成员函数 | C++17+ | Host、Device（非抛出接口） | Ascend 950 |
| [asc::std::inplace_vector::push_back](inplace_vector_push_back.md) | 成员函数 | C++17+ | Host（开启异常） | Ascend 950 |
| [asc::std::inplace_vector::reference](inplace_vector_reference.md) | 类型别名 | C++17+ | Host、Device（非抛出接口） | Ascend 950 |
| [asc::std::inplace_vector::rbegin](inplace_vector_rbegin.md) | 成员函数 | C++17+ | Host、Device（非抛出接口） | Ascend 950 |
| [asc::std::inplace_vector::rend](inplace_vector_rend.md) | 成员函数 | C++17+ | Host、Device（非抛出接口） | Ascend 950 |
| [asc::std::inplace_vector::reserve](inplace_vector_reserve.md) | 静态成员函数 | C++17+ | Host（开启异常） | Ascend 950 |
| [asc::std::inplace_vector::resize](inplace_vector_resize.md) | 成员函数 | C++17+ | Host（开启异常） | Ascend 950 |
| [asc::std::inplace_vector::reverse_iterator](inplace_vector_reverse_iterator.md) | 类型别名 | C++17+ | Host、Device（非抛出接口） | Ascend 950 |
| [asc::std::inplace_vector::size](inplace_vector_size.md) | 成员函数 | C++17+ | Host、Device（非抛出接口） | Ascend 950 |
| [asc::std::inplace_vector::size_type](inplace_vector_size_type.md) | 类型别名 | C++17+ | Host、Device（非抛出接口） | Ascend 950 |
| [asc::std::inplace_vector::swap](inplace_vector_swap.md) | 成员函数 | C++17+ | Host、Device（非抛出接口） | Ascend 950 |
| [asc::std::inplace_vector::try_emplace_back](inplace_vector_try_emplace_back.md) | 成员函数 | C++17+ | Host、Device（非抛出接口） | Ascend 950 |
| [asc::std::inplace_vector::try_push_back](inplace_vector_try_push_back.md) | 成员函数 | C++17+ | Host、Device（非抛出接口） | Ascend 950 |
| [asc::std::inplace_vector::unchecked_emplace_back](inplace_vector_unchecked_emplace_back.md) | 成员函数 | C++17+ | Host、Device（非抛出接口） | Ascend 950 |
| [asc::std::inplace_vector::unchecked_push_back](inplace_vector_unchecked_push_back.md) | 成员函数 | C++17+ | Host、Device（非抛出接口） | Ascend 950 |
| [asc::std::inplace_vector::value_type](inplace_vector_value_type.md) | 类型别名 | C++17+ | Host、Device（非抛出接口） | Ascend 950 |
| [asc::std::inplace_vector::~inplace_vector](inplace_vector_destructor_inplace_vector.md) | 析构函数 | C++17+ | Host、Device（非抛出接口） | Ascend 950 |
