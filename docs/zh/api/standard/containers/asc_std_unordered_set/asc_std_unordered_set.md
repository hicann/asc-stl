# 头文件asc/std/unordered_set

提供基于哈希组织且键唯一的关联容器

## 使用方式

```cpp
#include <asc/std/unordered_set>
```

SIMT 分组算子为每条记录分配独立 GM 行工作区，使用 asc::monotonic_arena 和 asc::arena_allocator 创建容器，合并重复标签。哈希表遍历示例使用与顺序无关的统计量。

## API列表

| API | 类型 | C++ 模式 | 可用位置 | 产品支持 |
| --- | --- | --- | --- | --- |
| [asc::std::unordered_set](unordered_set.md) | 类模板 | C++17+ | Host、AI Core SIMT编程 | Ascend 950 |
| [asc::std::unordered_set::begin](unordered_set_begin.md) | 成员函数 | C++17+ | Host、AI Core SIMT编程 | Ascend 950 |
| [asc::std::unordered_set::bucket_count](unordered_set_bucket_count.md) | 成员函数 | C++17+ | Host、AI Core SIMT编程 | Ascend 950 |
| [asc::std::unordered_set::clear](unordered_set_clear.md) | 成员函数 | C++17+ | Host、AI Core SIMT编程 | Ascend 950 |
| [asc::std::unordered_set::count](unordered_set_count.md) | 成员函数 | C++17+ | Host、AI Core SIMT编程 | Ascend 950 |
| [asc::std::unordered_set::empty](unordered_set_empty.md) | 成员函数 | C++17+ | Host、AI Core SIMT编程 | Ascend 950 |
| [asc::std::unordered_set::end](unordered_set_end.md) | 成员函数 | C++17+ | Host、AI Core SIMT编程 | Ascend 950 |
| [asc::std::unordered_set::find](unordered_set_find.md) | 成员函数 | C++17+ | Host、AI Core SIMT编程 | Ascend 950 |
| [asc::std::unordered_set::insert](unordered_set_insert.md) | 成员函数 | C++17+ | Host、AI Core SIMT编程 | Ascend 950 |
| [asc::std::unordered_set::iterator](unordered_set_iterator.md) | 类型别名 | C++17+ | Host、AI Core SIMT编程 | Ascend 950 |
| [asc::std::unordered_set::`operator=`](unordered_set_operator_assign.md) | 成员函数 | C++17+ | Host、AI Core SIMT编程 | Ascend 950 |
| [asc::std::unordered_set::size](unordered_set_size.md) | 成员函数 | C++17+ | Host、AI Core SIMT编程 | Ascend 950 |
| [asc::std::unordered_set::size_type](unordered_set_size_type.md) | 类型别名 | C++17+ | Host、AI Core SIMT编程 | Ascend 950 |
| [asc::std::unordered_set::unordered_set](unordered_set_unordered_set.md) | 构造函数 | C++17+ | Host、AI Core SIMT编程 | Ascend 950 |
