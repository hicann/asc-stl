# 头文件asc/std/cwctype

提供宽字符分类、大小写判断和大小写转换

## 使用方式

```cpp
#include <asc/std/cwctype>
```

通过 [wint_t](wint_t.md) 保存宽字符和 [WEOF](weof.md)。[iswalnum](iswalnum.md) 展示设备如何区分数字、英文字母和输入结束标记。分类描述符见 [wctype](wctype.md)，大小写转换描述符见 [wctrans](wctrans.md)。

## API列表

| API | 类型 | C++ 模式 | 可用位置 | 产品支持 |
| --- | --- | --- | --- | --- |
| [WEOF](weof.md) | 宏 | C++17+ | Host（完整接口）、Device（C locale相关接口） | Ascend 950 |
| [asc::std::wint_t](wint_t.md) | 类型别名 | C++17+ | Host（完整接口）、Device（C locale相关接口） | Ascend 950 |
| [asc::std::iswalnum](iswalnum.md) | 函数 | C++17+ | Host（完整接口）、Device（C locale相关接口） | Ascend 950 |
| [asc::std::iswalpha](iswalpha.md) | 函数 | C++17+ | Host（完整接口）、Device（C locale相关接口） | Ascend 950 |
| [asc::std::iswblank](iswblank.md) | 函数 | C++17+ | Host（完整接口）、Device（C locale相关接口） | Ascend 950 |
| [asc::std::iswcntrl](iswcntrl.md) | 函数 | C++17+ | Host（完整接口）、Device（C locale相关接口） | Ascend 950 |
| [asc::std::iswctype](iswctype.md) | 函数 | C++17+ | Host（完整接口）、Device（C locale相关接口） | Ascend 950 |
| [asc::std::iswdigit](iswdigit.md) | 函数 | C++17+ | Host（完整接口）、Device（C locale相关接口） | Ascend 950 |
| [asc::std::iswgraph](iswgraph.md) | 函数 | C++17+ | Host（完整接口）、Device（C locale相关接口） | Ascend 950 |
| [asc::std::iswlower](iswlower.md) | 函数 | C++17+ | Host（完整接口）、Device（C locale相关接口） | Ascend 950 |
| [asc::std::iswprint](iswprint.md) | 函数 | C++17+ | Host（完整接口）、Device（C locale相关接口） | Ascend 950 |
| [asc::std::iswpunct](iswpunct.md) | 函数 | C++17+ | Host（完整接口）、Device（C locale相关接口） | Ascend 950 |
| [asc::std::iswspace](iswspace.md) | 函数 | C++17+ | Host（完整接口）、Device（C locale相关接口） | Ascend 950 |
| [asc::std::iswupper](iswupper.md) | 函数 | C++17+ | Host（完整接口）、Device（C locale相关接口） | Ascend 950 |
| [asc::std::iswxdigit](iswxdigit.md) | 函数 | C++17+ | Host（完整接口）、Device（C locale相关接口） | Ascend 950 |
| [asc::std::towctrans](towctrans.md) | 函数 | C++17+ | Host（完整接口）、Device（C locale相关接口） | Ascend 950 |
| [asc::std::towlower](towlower.md) | 函数 | C++17+ | Host（完整接口）、Device（C locale相关接口） | Ascend 950 |
| [asc::std::towupper](towupper.md) | 函数 | C++17+ | Host（完整接口）、Device（C locale相关接口） | Ascend 950 |
| [asc::std::wctrans](wctrans.md) | 函数 | C++17+ | Host（完整接口）、Device（C locale相关接口） | Ascend 950 |
| [asc::std::wctrans_t](wctrans_t.md) | 类型别名 | C++17+ | Host（完整接口）、Device（C locale相关接口） | Ascend 950 |
| [asc::std::wctype](wctype.md) | 函数 | C++17+ | Host（完整接口）、Device（C locale相关接口） | Ascend 950 |
| [asc::std::wctype_t](wctype_t.md) | 类型别名 | C++17+ | Host（完整接口）、Device（C locale相关接口） | Ascend 950 |
