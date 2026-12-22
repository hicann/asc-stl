# Copyright 2026 湖北多样性算力应用创新研究院 (Hubei Institute for Heterogeneous Computing Applications)
#
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
# http://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.

cmake_minimum_required(VERSION 3.22)
if(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
    if(ASC_STL_EXPERIMENTAL_NPU_TESTS)
        set(CMAKE_ASC_ARCHITECTURES dav-3510 CACHE STRING "NPU architecture")
        find_package(ASC REQUIRED)
        project(asc_stl_experimental_cmath LANGUAGES ASC CXX)
    else()
        project(asc_stl_experimental_cmath LANGUAGES CXX)
    endif()
    include(CTest)
endif()
include("${CMAKE_CURRENT_LIST_DIR}/../support/suite.cmake")
if(BUILD_TESTING)
    asc_stl_experimental_suite(cmath simd)
endif()

if(BUILD_TESTING AND ASC_STL_EXPERIMENTAL_NPU_TESTS)
    find_package(Python3 REQUIRED COMPONENTS Interpreter)
    add_test(NAME experimental.cmath.precondition_codegen
        COMMAND ${Python3_EXECUTABLE} "${CMAKE_CURRENT_SOURCE_DIR}/check_codegen.py"
            "${CMAKE_ASC_COMPILER}" "$ENV{ASCEND_HOME_PATH}")
    asc_stl_kernel_case(cmath ub_functions simd ub_functions.asc)
    asc_stl_kernel_case(cmath simt simt simt.asc)
endif()

if(BUILD_TESTING AND CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    find_package(Python3 REQUIRED COMPONENTS Interpreter)
    get_filename_component(cmath_root "${CMAKE_CURRENT_SOURCE_DIR}/../../.." ABSOLUTE)
    foreach(language IN ITEMS 17 20)
        add_test(NAME experimental.cmath.preconditions.cxx${language}
            COMMAND ${Python3_EXECUTABLE} "${cmath_root}/experimental/test/cmath/verify_preconditions.py"
                "${CMAKE_CXX_COMPILER}" "${cmath_root}" "${language}")
    endforeach()
endif()
