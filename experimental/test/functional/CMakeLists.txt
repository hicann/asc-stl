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
project(asc_stl_experimental_functional_tests LANGUAGES CXX)

include(CTest)
if(BUILD_TESTING)
    foreach(language IN ITEMS 17 20)
        set(executable experimental_functional_${language})
        add_executable(${executable} ../host_functional.cpp)
        set_target_properties(${executable} PROPERTIES
            CXX_STANDARD ${language} CXX_STANDARD_REQUIRED ON CXX_EXTENSIONS OFF)
        target_include_directories(${executable} PRIVATE
            "${CMAKE_CURRENT_SOURCE_DIR}/../../include"
            "${CMAKE_CURRENT_SOURCE_DIR}/../../../include")
        add_test(NAME experimental.functional.cxx${language} COMMAND ${executable})
    endforeach()
endif()
