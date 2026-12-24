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
    option(ASC_STL_EXPERIMENTAL_NPU_TESTS "Build the selected 950 device suites" OFF)
    set(ASC_STL_EXPERIMENTAL_CANNSIM_SOC "" CACHE STRING "Optional CANNsim model name")
    if(ASC_STL_EXPERIMENTAL_NPU_TESTS)
        set(CMAKE_ASC_ARCHITECTURES dav-3510 CACHE STRING "NPU architecture")
        find_package(ASC REQUIRED)
        project(asc_stl_experimental_mdspan LANGUAGES ASC CXX)
    else()
        project(asc_stl_experimental_mdspan LANGUAGES CXX)
    endif()
    include(CTest)
endif()
if(NOT BUILD_TESTING)
    return()
endif()

get_filename_component(root "${CMAKE_CURRENT_SOURCE_DIR}/../../.." ABSOLUTE)
set(mdspan_includes "${root}/experimental/include" ${ASC_STL_EXPERIMENTAL_DEPENDENCIES} "${root}/include")
if(ASC_STL_EXPERIMENTAL_NPU_TESTS)
    find_package(Python3 REQUIRED COMPONENTS Interpreter)
    if(ASC_STL_EXPERIMENTAL_CANNSIM_SOC)
        find_program(cannsim NAMES cannsim REQUIRED)
    endif()
endif()

function(add_mdspan_device_target target mode language)
    add_executable(${target} contract.asc)
    set_target_properties(${target} PROPERTIES LINKER_LANGUAGE CXX)
    target_include_directories(${target} PRIVATE ${mdspan_includes} "${root}" "$ENV{ASCEND_HOME_PATH}/include")
    target_link_directories(${target} PRIVATE "$ENV{ASCEND_HOME_PATH}/lib64")
    target_link_libraries(${target} PRIVATE ascendc_runtime ascendcl runtime register error_manager profapi
        ge_common_base unified_dlog mmpa dl ascend_dump c_sec)
    target_compile_options(${target} PRIVATE --asc-aicore-lang --npu-arch=dav-3510 -std=c++${language} -O2)
    if(language EQUAL 20)
        target_compile_options(${target} PRIVATE -U__cpp_concepts -Wno-builtin-macro-redefined)
    endif()
    if(mode STREQUAL "aiv")
        target_compile_definitions(${target} PRIVATE asc_stl_lib_test_mdspan_aiv=1)
    elseif(mode STREQUAL "pure")
        target_compile_options(${target} PRIVATE --enable-simt)
    endif()
endfunction()

foreach(language IN ITEMS 17 20)
    set(host experimental_mdspan_${language})
    add_executable(${host} ../host_mdspan.cpp)
    set_target_properties(${host} PROPERTIES CXX_STANDARD ${language} CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
    target_include_directories(${host} PRIVATE ${mdspan_includes})
    if(MSVC)
        target_compile_options(${host} PRIVATE /UNDEBUG)
    else()
        target_compile_options(${host} PRIVATE -UNDEBUG)
    endif()
    add_test(NAME experimental.mdspan.cxx${language} COMMAND ${host})

    if(ASC_STL_EXPERIMENTAL_NPU_TESTS)
        foreach(mode IN ITEMS aiv mixed pure)
            set(target experimental_mdspan_${mode}_${language})
            add_mdspan_device_target(${target} ${mode} ${language})
            set(test_name experimental.mdspan.${mode}.cxx${language})
            add_test(NAME ${test_name}.hardware COMMAND "${Python3_EXECUTABLE}" "${root}/scripts/run_hardware_case.py"
                --timeout 30 --grace 10 --log "${CMAKE_CURRENT_BINARY_DIR}/${target}-hardware.log"
                --expected-marker EXPERIMENTAL_MDSPAN_PASS -- "$<TARGET_FILE:${target}>")
            set_tests_properties(${test_name}.hardware PROPERTIES TIMEOUT 50 RUN_SERIAL YES)
            if(ASC_STL_EXPERIMENTAL_CANNSIM_SOC)
                # The simulator uses the CTest deadline. Only the hardware binary sets ACL timeouts.
                add_mdspan_device_target(${target}_cannsim ${mode} ${language})
                target_compile_definitions(${target}_cannsim PRIVATE asc_stl_lib_test_cannsim=1)
                add_dependencies(${target} ${target}_cannsim)
                set(simulator_mode)
                if(mode STREQUAL "pure")
                    set(simulator_mode -u pure)
                endif()
                add_test(NAME ${test_name}.cannsim COMMAND "${cannsim}" record -s "${ASC_STL_EXPERIMENTAL_CANNSIM_SOC}"
                    -o "${CMAKE_CURRENT_BINARY_DIR}/${target}-simulation" ${simulator_mode} "$<TARGET_FILE:${target}_cannsim>")
                set_tests_properties(${test_name}.cannsim PROPERTIES TIMEOUT 120 RUN_SERIAL YES
                    FAIL_REGULAR_EXPRESSION "EXPERIMENTAL_MDSPAN_FAIL")
            endif()
        endforeach()
    endif()
endforeach()

# Re-run the public contracts with library checks explicitly enabled.
if(BUILD_TESTING)
    add_executable(experimental_mdspan_checked ../host_mdspan.cpp)
    target_compile_features(experimental_mdspan_checked PRIVATE cxx_std_20)
    target_compile_definitions(experimental_mdspan_checked PRIVATE asc_stl_lib_enable_host_assertions)
    target_include_directories(experimental_mdspan_checked PRIVATE
        ${mdspan_includes})
    add_test(NAME experimental.mdspan.checked COMMAND experimental_mdspan_checked)
endif()
