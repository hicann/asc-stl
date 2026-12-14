# 头文件asc/std/set

提供按键排序且键唯一的关联容器

## 使用方式

```cpp
#include <asc/std/set>
```

SIMT 分组算子为每条记录分配独立 GM 行工作区，使用 asc::monotonic_arena 和 asc::arena_allocator 创建容器，合并重复标签。有序表的迭代示例按标签的升序输出。

## API列表

| API | 类型 | C++ 模式 | 可用位置 | 产品支持 |
| --- | --- | --- | --- | --- |
| [asc::std::set](set.md) | 类模板 | C++17+ | Host、AI Core SIMT编程 | Ascend 950 |
| [asc::std::set::begin](set_begin.md) | 成员函数 | C++17+ | Host、AI Core SIMT编程 | Ascend 950 |
| [asc::std::set::clear](set_clear.md) | 成员函数 | C++17+ | Host、AI Core SIMT编程 | Ascend 950 |
| [asc::std::set::count](set_count.md) | 成员函数 | C++17+ | Host、AI Core SIMT编程 | Ascend 950 |
| [asc::std::set::empty](set_empty.md) | 成员函数 | C++17+ | Host、AI Core SIMT编程 | Ascend 950 |
| [asc::std::set::end](set_end.md) | 成员函数 | C++17+ | Host、AI Core SIMT编程 | Ascend 950 |
| [asc::std::set::find](set_find.md) | 成员函数 | C++17+ | Host、AI Core SIMT编程 | Ascend 950 |
| [asc::std::set::insert](set_insert.md) | 成员函数 | C++17+ | Host、AI Core SIMT编程 | Ascend 950 |
| [asc::std::set::iterator](set_iterator.md) | 类型别名 | C++17+ | Host、AI Core SIMT编程 | Ascend 950 |
| [asc::std::set::`operator=`](set_operator_assign.md) | 成员函数 | C++17+ | Host、AI Core SIMT编程 | Ascend 950 |
| [asc::std::set::set](set_set.md) | 构造函数 | C++17+ | Host、AI Core SIMT编程 | Ascend 950 |
| [asc::std::set::size](set_size.md) | 成员函数 | C++17+ | Host、AI Core SIMT编程 | Ascend 950 |
| [asc::std::set::size_type](set_size_type.md) | 类型别名 | C++17+ | Host、AI Core SIMT编程 | Ascend 950 |
| [asc::std::set::value_type](set_value_type.md) | 类型别名 | C++17+ | Host、AI Core SIMT编程 | Ascend 950 |
