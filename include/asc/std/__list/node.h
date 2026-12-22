/*
 * Copyright 2026 湖北多样性算力应用创新研究院 (Hubei Institute for Heterogeneous Computing Applications)
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#ifndef asc_stl_lib_guard_std_detail_list_node_h
#define asc_stl_lib_guard_std_detail_list_node_h

#include <asc/__config>

#if defined(asc_stl_lib_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_msvc)
#pragma system_header
#endif

CANN_ASC_STL_BEGIN_NAMESPACE

namespace detail {

// Doubly-linked node backing asc::std::list.  The links are raw pointers so
// the node layout stays addressable without instantiating the container's
// allocator rebound to the node type.
template <class T>
struct list_link {
    list_link* previous;
    list_link* next;
};

template <class T>
struct list_node : list_link<T> {
    T value;

    template <class... Args>
    CANN_ASC_STL_HOST_SIMT_API list_node(list_link<T>* before, list_link<T>* after, Args&&... args)
        : list_link<T>{before, after}, value(static_cast<Args&&>(args)...)
    {}
};

}  // namespace detail

CANN_ASC_STL_END_NAMESPACE

#endif  // asc_stl_lib_guard_std_detail_list_node_h
