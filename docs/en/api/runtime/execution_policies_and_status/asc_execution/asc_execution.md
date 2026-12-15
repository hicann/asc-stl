# Header asc/execution

Defines execution status and error categories for host and device code.

## Usage

```cpp
#include <asc/execution>
```

## API List

| API | Kind | C++ Mode | Availability | Product Support |
| --- | --- | --- | --- | --- |
| [asc::execution_errc](execution_errc.md) | Enum | C++17+ | Host and device | Ascend 950 |
| [asc::execution_errc::backend_error](execution_errc_backend_error.md) | Enumerator | C++17+ | Host and device | Ascend 950 |
| [asc::execution_errc::insufficient_storage](execution_errc_insufficient_storage.md) | Enumerator | C++17+ | Host and device | Ascend 950 |
| [asc::execution_errc::invalid_argument](execution_errc_invalid_argument.md) | Enumerator | C++17+ | Host and device | Ascend 950 |
| [asc::execution_errc::success](execution_errc_success.md) | Enumerator | C++17+ | Host and device | Ascend 950 |
| [asc::execution_errc::unsupported](execution_errc.md) | Enumerator | C++17+ | Host and device | Ascend 950 |
| [asc::execution_errc::resource_exhausted](execution_errc.md) | Enumerator | C++17+ | Host and device | Ascend 950 |
| [asc::execution_errc::timeout](execution_errc.md) | Enumerator | C++17+ | Host and device | Ascend 950 |
| [asc::execution_status](execution_status.md) | Class | C++17+ | Host and device | Ascend 950 |
| [asc::execution_status::code](execution_status_code.md) | Member function | C++17+ | Host and device | Ascend 950 |
| [asc::execution_status::execution_status](execution_status_execution_status.md) | Constructor | C++17+ | Host and device | Ascend 950 |
| [asc::execution_status::native_code](execution_status_native_code.md) | Member function | C++17+ | Host and device | Ascend 950 |
| [asc::execution_status::success](execution_status_success.md) | Member function | C++17+ | Host and device | Ascend 950 |

## Checking return values

When a function returns `execution_status`, check `success()`. This class is marked `[[nodiscard]]`. Use `code()` to identify failures. Only `backend_error` retains a native backend error number. All other categories return zero from `native_code()`. See [execution_errc](execution_errc.md) for numeric values and meanings.

For fixed-size operations that write their results and return `void`, meet the length, address and numeric preconditions before the call. Disabling library assertions leaves run-time error reporting in status-returning interfaces intact.
