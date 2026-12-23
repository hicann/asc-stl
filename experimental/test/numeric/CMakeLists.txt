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
if(ASC_STL_EXPERIMENTAL_NPU_TESTS)
    set(CMAKE_ASC_ARCHITECTURES dav-3510 CACHE STRING "NPU architecture")
    find_package(ASC REQUIRED)
    project(asc_stl_experimental_numeric_tests LANGUAGES ASC CXX)
else()
    project(asc_stl_experimental_numeric_tests LANGUAGES CXX)
endif()

include(CTest)
if(BUILD_TESTING)
    foreach(language IN ITEMS 17 20)
        set(executable experimental_numeric_${language})
        add_executable(${executable} ../host_numeric.cpp)
        set_target_properties(${executable} PROPERTIES
            CXX_STANDARD ${language} CXX_STANDARD_REQUIRED ON CXX_EXTENSIONS OFF)
        target_include_directories(${executable} PRIVATE
            "${CMAKE_CURRENT_SOURCE_DIR}/../../include"
            "${CMAKE_CURRENT_SOURCE_DIR}/../../../include")
        add_test(NAME experimental.numeric.cxx${language} COMMAND ${executable})
    endforeach()
endif()

if(BUILD_TESTING AND ASC_STL_EXPERIMENTAL_NPU_TESTS)
    foreach(order IN ITEMS bit_first numeric_first)
        set(order_target numeric_${order}_headers)
        add_library(${order_target} OBJECT bit_include_order.asc)
        target_include_directories(${order_target} PRIVATE
            "../../include" ${ASC_STL_EXPERIMENTAL_DEPENDENCIES} "../../../include" "$ENV{ASCEND_HOME_PATH}/include")
        target_compile_options(${order_target} PRIVATE
            --asc-aicore-lang --npu-arch=${CMAKE_ASC_ARCHITECTURES} -std=c++17 -O2)
        if(order STREQUAL "bit_first")
            target_compile_definitions(${order_target} PRIVATE asc_stl_lib_test_bit_first=1)
        endif()
    endforeach()
    add_executable(experimental_numeric_kernel statistics.asc contracts.asc kernel_driver.cpp)
    set_target_properties(experimental_numeric_kernel PROPERTIES LINKER_LANGUAGE CXX)
    target_include_directories(experimental_numeric_kernel PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/../../include" "${CMAKE_CURRENT_SOURCE_DIR}/../../../include" "$ENV{ASCEND_HOME_PATH}/include")
    target_link_directories(experimental_numeric_kernel PRIVATE "$ENV{ASCEND_HOME_PATH}/lib64")
    target_link_libraries(experimental_numeric_kernel PRIVATE ascendc_runtime ascendcl runtime register error_manager
        profapi ge_common_base unified_dlog mmpa dl ascend_dump c_sec)
    target_compile_options(experimental_numeric_kernel PRIVATE
        $<$<COMPILE_LANGUAGE:ASC>:--asc-aicore-lang --npu-arch=dav-3510 -std=c++17 -O2>)
    add_test(NAME experimental.numeric.kernel.hardware COMMAND experimental_numeric_kernel --hardware)
endif()
