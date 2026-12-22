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

function(asc_stl_kernel_case header suffix mode)
    cmake_parse_arguments(PARSE_ARGV 3 case "" "STANDARD" "")
    if(NOT case_STANDARD)
        set(case_STANDARD 17)
    endif()
    get_filename_component(root "${CMAKE_CURRENT_SOURCE_DIR}/../../.." ABSOLUTE)
    set(target experimental_${header}_${suffix})
    add_executable(${target} ${case_UNPARSED_ARGUMENTS} ../support/kernel_driver.cpp)
    set_target_properties(${target} PROPERTIES LINKER_LANGUAGE CXX)
    target_include_directories(${target} PRIVATE "${root}/experimental/include" ${ASC_STL_EXPERIMENTAL_DEPENDENCIES}
        "${root}/include" "$ENV{ASCEND_HOME_PATH}/include")
    target_link_directories(${target} PRIVATE "$ENV{ASCEND_HOME_PATH}/lib64")
    target_link_libraries(${target} PRIVATE ascendc_runtime ascendcl runtime register error_manager profapi
        ge_common_base unified_dlog mmpa dl ascend_dump c_sec)
    target_compile_options(${target} PRIVATE $<$<COMPILE_LANGUAGE:ASC>:--asc-aicore-lang --npu-arch=dav-3510 -std=c++${case_STANDARD} -O2>)
    if(mode STREQUAL "simt")
        target_compile_options(${target} PRIVATE $<$<COMPILE_LANGUAGE:ASC>:--enable-simt>)
    endif()
    add_test(NAME experimental.${header}.${suffix}.hardware COMMAND ${target} --hardware)
    set_tests_properties(experimental.${header}.${suffix}.hardware PROPERTIES TIMEOUT 90 RUN_SERIAL TRUE)
    if(ASC_STL_EXPERIMENTAL_CANNSIM_SOC)
        find_program(cannsim NAMES cannsim REQUIRED)
        add_test(NAME experimental.${header}.${suffix}.cannsim COMMAND bash "${root}/test/scripts/run_cannsim_test.sh"
            "${cannsim}" "$<TARGET_FILE:${target}>" "${ASC_STL_EXPERIMENTAL_CANNSIM_SOC}"
            "${CMAKE_CURRENT_BINARY_DIR}/${suffix}-results" "$ENV{ASCEND_HOME_PATH}/lib64" "EXPERIMENTAL_KERNEL_PASS")
        set_tests_properties(experimental.${header}.${suffix}.cannsim PROPERTIES TIMEOUT 360 RUN_SERIAL TRUE)
    endif()
endfunction()

# Each suite can be configured alone, or added from experimental/CMakeLists.txt.
function(asc_stl_experimental_suite header mode)
    get_filename_component(root "${CMAKE_CURRENT_SOURCE_DIR}/../../.." ABSOLUTE)
    foreach(language IN ITEMS 17 20)
        set(target experimental_${header}_${language})
        add_executable(${target} ../host_${header}.cpp)
        set_target_properties(${target} PROPERTIES CXX_STANDARD ${language} CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
        target_include_directories(${target} PRIVATE "${root}/experimental/include" "${root}/include")
        add_test(NAME experimental.${header}.cxx${language} COMMAND ${target})
    endforeach()

    if(ASC_STL_EXPERIMENTAL_NPU_TESTS)
        asc_stl_kernel_case(${header} kernel ${mode} contract.asc)
    endif()
endfunction()
