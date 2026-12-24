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
        project(asc_stl_experimental_pipeline LANGUAGES ASC CXX)
    else()
        project(asc_stl_experimental_pipeline LANGUAGES CXX)
    endif()
    include(CTest)
endif()
if(NOT BUILD_TESTING)
    return()
endif()

include("${CMAKE_CURRENT_LIST_DIR}/../support/suite.cmake")
asc_stl_experimental_suite(pipeline simt)

add_executable(experimental_pipeline_checked ../host_pipeline.cpp)
target_compile_features(experimental_pipeline_checked PRIVATE cxx_std_20)
target_compile_definitions(experimental_pipeline_checked PRIVATE asc_stl_lib_enable_host_assertions)
target_include_directories(experimental_pipeline_checked PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/../../include" "${CMAKE_CURRENT_SOURCE_DIR}/../../../include")
add_test(NAME experimental.pipeline.checked COMMAND experimental_pipeline_checked)

if(NOT ASC_STL_EXPERIMENTAL_NPU_TESTS)
    return()
endif()

foreach(suite IN ITEMS kernel ring handoff timed)
    if(suite STREQUAL "kernel")
        set(source contract.asc)
    else()
        set(source ${suite}.asc)
        asc_stl_kernel_case(pipeline ${suite} simt ${source})
    endif()
    asc_stl_kernel_case(pipeline ${suite}20 simt ${source})
    set(target experimental_pipeline_${suite})
    target_compile_options(${target}20 PRIVATE $<$<COMPILE_LANGUAGE:ASC>:-std=c++20>)
    set_target_properties(${target}20 PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED ON)
    foreach(test IN ITEMS ${target} ${target}20)
        target_compile_definitions(${test} PRIVATE asc_stl_lib_test_record_stride=128 asc_stl_lib_test_op_timeout_seconds=10)
        if(DEFINED ASC_STL_EXPERIMENTAL_SIMT_CLOCK_HZ)
            target_compile_definitions(${test} PRIVATE
                asc_stl_lib_experimental_simt_clock_hz=${ASC_STL_EXPERIMENTAL_SIMT_CLOCK_HZ})
        endif()
    endforeach()
endforeach()

function(asc_stl_pipeline_reject case language diagnostic)
    set(name experimental.pipeline.reject_${case}_${language})
    add_test(NAME ${name} COMMAND "${CMAKE_ASC_COMPILER}"
        --asc-aicore-lang --npu-arch=dav-3510 -std=c++${language} -Dasc_stl_lib_test_pipeline_case_${case} ${ARGN}
        "-I${CMAKE_CURRENT_SOURCE_DIR}/../../include" "-I${CMAKE_CURRENT_SOURCE_DIR}/../../../include"
        -c "${CMAKE_CURRENT_SOURCE_DIR}/unsupported.asc" -o "${CMAKE_CURRENT_BINARY_DIR}/${name}.o")
    set_tests_properties(${name} PROPERTIES PASS_REGULAR_EXPRESSION "${diagnostic}")
endfunction()
foreach(language IN ITEMS 17 20)
    asc_stl_pipeline_reject(aiv ${language} "no member named 'make_pipeline'")
    asc_stl_pipeline_reject(vf ${language} "no member named 'make_pipeline'")
    asc_stl_pipeline_reject(zero ${language} "pipeline requires at least one stage" --enable-simt)
    asc_stl_pipeline_reject(scope ${language} "pipeline shared state requires block scope" --enable-simt)
    asc_stl_pipeline_reject(align ${language} "copy alignment must be a power of two" --enable-simt)
    asc_stl_pipeline_reject(count ${language} "no matching function.*make_pipeline" --enable-simt)
    asc_stl_pipeline_reject(role ${language} "no type named 'pipeline_role'" --enable-simt)
    asc_stl_pipeline_reject(copy ${language} "deleted constructor" --enable-simt)
    asc_stl_pipeline_reject(type ${language} "copy requires a trivially copyable element" --enable-simt)
    asc_stl_pipeline_reject(zero_factor ${language} "scaling factor must be positive" --enable-simt)
    asc_stl_pipeline_reject(zero_denominator ${language} "scaling denominator must be positive" --enable-simt)
    asc_stl_pipeline_reject(frequency ${language} "deleted.*consumer_wait_for|consumer_wait_for.*deleted"
        --enable-simt -Uasc_stl_lib_experimental_simt_clock_hz)
    asc_stl_pipeline_reject(clock ${language} "no member named 'now'" --enable-simt)
endforeach()
