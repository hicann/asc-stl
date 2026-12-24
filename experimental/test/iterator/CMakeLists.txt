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
    option(ASC_STL_EXPERIMENTAL_NPU_TESTS "Build the iterator device tests" OFF)
    set(ASC_STL_EXPERIMENTAL_CANNSIM_SOC "" CACHE STRING "Optional CANNsim model name")
    if(ASC_STL_EXPERIMENTAL_NPU_TESTS)
        set(CMAKE_ASC_ARCHITECTURES dav-3510 CACHE STRING "NPU architecture")
        find_package(ASC REQUIRED)
        project(asc_stl_experimental_iterator_tests LANGUAGES ASC CXX)
    else()
        project(asc_stl_experimental_iterator_tests LANGUAGES CXX)
    endif()
    include(CTest)
endif()

if(BUILD_TESTING)
    include(../support/suite.cmake)
    asc_stl_experimental_suite(iterator simd)
    if(ASC_STL_EXPERIMENTAL_NPU_TESTS)
        asc_stl_kernel_case(iterator simt simt contract.asc)
    endif()
endif()

# Re-run the public contracts with library checks explicitly enabled.
if(BUILD_TESTING)
    add_executable(experimental_iterator_checked ../host_iterator.cpp)
    target_compile_features(experimental_iterator_checked PRIVATE cxx_std_20)
    target_compile_definitions(experimental_iterator_checked PRIVATE asc_stl_lib_enable_host_assertions)
    target_include_directories(experimental_iterator_checked PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/../../include" "${CMAKE_CURRENT_SOURCE_DIR}/../../../include")
    add_test(NAME experimental.iterator.checked COMMAND experimental_iterator_checked)
endif()
