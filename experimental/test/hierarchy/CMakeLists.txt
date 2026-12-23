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
        project(asc_stl_experimental_hierarchy LANGUAGES ASC CXX)
    else()
        project(asc_stl_experimental_hierarchy LANGUAGES CXX)
    endif()
    include(CTest)
endif()
include("${CMAKE_CURRENT_LIST_DIR}/../support/suite.cmake")
if(BUILD_TESTING)
    asc_stl_experimental_suite(hierarchy simt)
    foreach(language IN ITEMS 17 20)
        target_sources(experimental_hierarchy_${language} PRIVATE standard_first.cpp)
    endforeach()
endif()

if(BUILD_TESTING AND ASC_STL_EXPERIMENTAL_NPU_TESTS)
    asc_stl_kernel_case(hierarchy mixed simd mixed.asc)
    target_compile_definitions(experimental_hierarchy_mixed PRIVATE asc_stl_lib_test_record_stride=128)
endif()

if(BUILD_TESTING AND ASC_STL_EXPERIMENTAL_NPU_TESTS)
    foreach(mode IN ITEMS simt cce)
        set(target experimental_hierarchy_compile_${mode})
        add_library(${target} OBJECT ../device_hierarchy.asc)
        target_include_directories(${target} PRIVATE "../../include" ${ASC_STL_EXPERIMENTAL_DEPENDENCIES} "../../../include")
        target_compile_options(${target} PRIVATE --asc-aicore-lang --npu-arch=dav-3510 -std=c++17)
        if(mode STREQUAL "simt")
            target_compile_options(${target} PRIVATE --enable-simt)
            target_compile_definitions(${target} PRIVATE asc_stl_lib_test_hierarchy_simt=1)
        endif()
    endforeach()
endif()
