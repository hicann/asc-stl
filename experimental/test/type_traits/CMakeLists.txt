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
project(asc_stl_experimental_type_traits_tests LANGUAGES CXX)

include(CTest)
option(ASC_STL_EXPERIMENTAL_TYPE_TRAITS_DEVICE_TESTS "Compile the experimental type traits for dav-3510" OFF)
if(BUILD_TESTING)
    set(experimental_include "${CMAKE_CURRENT_SOURCE_DIR}/../../include")
    set(standard_include "${CMAKE_CURRENT_SOURCE_DIR}/../../../include")
    if(ASC_STL_EXPERIMENTAL_TYPE_TRAITS_DEVICE_TESTS)
        find_program(ASC_STL_EXPERIMENTAL_TYPE_TRAITS_BISHENG NAMES bisheng REQUIRED)
    endif()
    foreach(language IN ITEMS 17 20)
        set(executable experimental_type_traits_${language})
        add_executable(${executable} ../host_type_traits.cpp)
        set_target_properties(${executable} PROPERTIES
            CXX_STANDARD ${language} CXX_STANDARD_REQUIRED ON CXX_EXTENSIONS OFF)
        target_include_directories(${executable} PRIVATE
            "${experimental_include}"
            "${standard_include}")
        add_test(NAME experimental.type_traits.cxx${language} COMMAND ${executable})

        if(ASC_STL_EXPERIMENTAL_TYPE_TRAITS_DEVICE_TESTS)
            set(language_options)
            if(language EQUAL 20)
                # Match the CANN headers' compatibility mode for BiSheng.
                list(APPEND language_options -U__cpp_concepts -Wno-builtin-macro-redefined)
            endif()
            foreach(mode IN ITEMS cce simt)
                set(mode_options)
                if(mode STREQUAL "simt")
                    list(APPEND mode_options --enable-simt)
                endif()
                add_test(NAME experimental.type_traits.${mode}.cxx${language}
                    COMMAND "${ASC_STL_EXPERIMENTAL_TYPE_TRAITS_BISHENG}"
                        --asc-aicore-lang --npu-arch=dav-3510 -std=c++${language} -O2
                        ${language_options} ${mode_options}
                        "-I${experimental_include}" "-I${standard_include}"
                        -c "${CMAKE_CURRENT_SOURCE_DIR}/../device_type_traits.asc"
                        -o "${CMAKE_CURRENT_BINARY_DIR}/type_traits_${mode}_${language}.o")
            endforeach()
        endif()
    endforeach()
endif()
