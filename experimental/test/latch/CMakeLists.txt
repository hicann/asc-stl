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
if(CMAKE_CURRENT_SOURCE_DIR STREQUAL CMAKE_SOURCE_DIR)
    if(ASC_STL_EXPERIMENTAL_NPU_TESTS)
        set(CMAKE_ASC_ARCHITECTURES dav-3510 CACHE STRING "NPU architecture")
        find_package(ASC REQUIRED)
        project(asc_stl_experimental_latch LANGUAGES ASC CXX)
    else()
        project(asc_stl_experimental_latch LANGUAGES CXX)
    endif()
    include(CTest)
endif()
if(NOT BUILD_TESTING)
    return()
endif()

include("${CMAKE_CURRENT_LIST_DIR}/../support/suite.cmake")
asc_stl_experimental_suite(latch simt)

add_executable(experimental_latch_checked ../host_latch.cpp)
target_compile_features(experimental_latch_checked PRIVATE cxx_std_20)
target_compile_definitions(experimental_latch_checked PRIVATE asc_stl_lib_enable_host_assertions)
target_include_directories(experimental_latch_checked PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/../../include" "${CMAKE_CURRENT_SOURCE_DIR}/../../../include")
add_test(NAME experimental.latch.checked COMMAND experimental_latch_checked)

if(NOT ASC_STL_EXPERIMENTAL_NPU_TESTS)
    return()
endif()

asc_stl_kernel_case(latch kernel20 simt contract.asc)
target_compile_options(experimental_latch_kernel20 PRIVATE $<$<COMPILE_LANGUAGE:ASC>:-std=c++20>)
set_target_properties(experimental_latch_kernel20 PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED ON)
foreach(target IN ITEMS experimental_latch_kernel experimental_latch_kernel20)
    target_compile_definitions(${target} PRIVATE asc_stl_lib_test_record_stride=8 asc_stl_lib_test_op_timeout_seconds=10)
endforeach()

foreach(language IN ITEMS 17 20)
    asc_stl_kernel_case(latch device_${language} simt device.asc)
    set(target experimental_latch_device_${language})
    target_compile_definitions(${target} PRIVATE asc_stl_lib_test_record_stride=256 asc_stl_lib_test_op_timeout_seconds=10)
    set_target_properties(${target} PROPERTIES CXX_STANDARD ${language} CXX_STANDARD_REQUIRED ON)
    target_compile_options(${target} PRIVATE $<$<COMPILE_LANGUAGE:ASC>:-std=c++${language}>)
endforeach()

function(asc_stl_latch_reject case language diagnostic)
    set(name experimental.latch.reject_${case}_${language})
    add_test(NAME ${name} COMMAND "${CMAKE_ASC_COMPILER}"
        --asc-aicore-lang --npu-arch=dav-3510 -std=c++${language} ${ARGN}
        "-I${CMAKE_CURRENT_SOURCE_DIR}/../../include" "-I${CMAKE_CURRENT_SOURCE_DIR}/../../../include"
        -c "${CMAKE_CURRENT_SOURCE_DIR}/unsupported.asc" -o "${CMAKE_CURRENT_BINARY_DIR}/${name}.o")
    set_tests_properties(${name} PROPERTIES PASS_REGULAR_EXPRESSION "${diagnostic}")
endfunction()
foreach(language IN ITEMS 17 20)
    asc_stl_latch_reject(scope ${language} "invalid latch scope" --enable-simt -Dasc_stl_lib_test_latch_invalid_scope)
    foreach(scope IN ITEMS block device)
        asc_stl_latch_reject(aiv_${scope} ${language} "no matching constructor|deleted constructor"
            -Dasc_stl_lib_test_latch_scope=${scope})
        asc_stl_latch_reject(mixed_vf_${scope} ${language} "no member named 'wait'"
            -Dasc_stl_lib_test_latch_scope=${scope} -Dasc_stl_lib_test_latch_mixed_vf)
    endforeach()
endforeach()
