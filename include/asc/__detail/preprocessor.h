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

#ifndef asc_stl_lib_guard_detail_preprocessor_h
#define asc_stl_lib_guard_detail_preprocessor_h

// Reserved preprocessing vocabulary. Nothing inside the library consumes
// these helpers yet - they are the designated spelling for any future
// macro-machinery need (overload families, token pasting, stringization) so
// such code does not reinvent local variants. Adding consumers is welcome;
// do not copy the patterns ad hoc into feature headers instead of here.

#define CANN_ASC_STL_DETAIL_PP_EXPAND(...) __VA_ARGS__
#define CANN_ASC_STL_DETAIL_PP_CAT_IMPL(left, right) left##right
#define CANN_ASC_STL_DETAIL_PP_CAT(left, right) CANN_ASC_STL_DETAIL_PP_CAT_IMPL(left, right)
#define CANN_ASC_STL_DETAIL_PP_STRINGIZE_IMPL(value) #value
#define CANN_ASC_STL_DETAIL_PP_STRINGIZE(value) CANN_ASC_STL_DETAIL_PP_STRINGIZE_IMPL(value)
#define CANN_ASC_STL_DETAIL_PP_EMPTY()
#define CANN_ASC_STL_DETAIL_PP_COMMA() ,

#endif  // asc_stl_lib_guard_detail_preprocessor_h
