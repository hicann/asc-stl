# 头文件asc/std/map

提供按键排序的键值关联容器

## 使用方式

```cpp
#include <asc/std/map>
```

SIMT 分组算子为每条记录分配独立 GM 行工作区，使用 asc::monotonic_arena 和 asc::arena_allocator 创建容器，合并重复标签。有序表的迭代示例按标签的升序输出。

## API列表

| API | 类型 | C++ 模式 | 可用位置 | 产品支持 |
| --- | --- | --- | --- | --- |
| [asc::std::map](map.md) | 类模板 | C++17+ | Host、AI Core SIMT编程 | Ascend 950 |
| [asc::std::map::begin](map_begin.md) | 成员函数 | C++17+ | Host、AI Core SIMT编程 | Ascend 950 |
| [asc::std::map::clear](map_clear.md) | 成员函数 | C++17+ | Host、AI Core SIMT编程 | Ascend 950 |
| [asc::std::map::count](map_count.md) | 成员函数 | C++17+ | Host、AI Core SIMT编程 | Ascend 950 |
| [asc::std::map::empty](map_empty.md) | 成员函数 | C++17+ | Host、AI Core SIMT编程 | Ascend 950 |
| [asc::std::map::end](map_end.md) | 成员函数 | C++17+ | Host、AI Core SIMT编程 | Ascend 950 |
| [asc::std::map::find](map_find.md) | 成员函数 | C++17+ | Host、AI Core SIMT编程 | Ascend 950 |
| [asc::std::map::insert](map_insert.md) | 成员函数 | C++17+ | Host、AI Core SIMT编程 | Ascend 950 |
| [asc::std::map::iterator](map_iterator.md) | 类型别名 | C++17+ | Host、AI Core SIMT编程 | Ascend 950 |
| [asc::std::map::map](map_map.md) | 构造函数 | C++17+ | Host、AI Core SIMT编程 | Ascend 950 |
| [asc::std::map::`operator=`](map_operator_assign.md) | 成员函数 | C++17+ | Host、AI Core SIMT编程 | Ascend 950 |
| [asc::std::map::operator\[\]](map_operator_subscript.md) | 成员函数 | C++17+ | Host、AI Core SIMT编程 | Ascend 950 |
| [asc::std::map::size](map_size.md) | 成员函数 | C++17+ | Host、AI Core SIMT编程 | Ascend 950 |
| [asc::std::map::size_type](map_size_type.md) | 类型别名 | C++17+ | Host、AI Core SIMT编程 | Ascend 950 |
| [asc::std::map::value_type](map_value_type.md) | 类型别名 | C++17+ | Host、AI Core SIMT编程 | Ascend 950 |
