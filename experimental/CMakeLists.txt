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
option(ASC_STL_EXPERIMENTAL_NPU_TESTS "Build the selected 950 device suites" OFF)
set(ASC_STL_EXPERIMENTAL_CANNSIM_SOC "" CACHE STRING "Optional CANNsim model name")
if(ASC_STL_EXPERIMENTAL_NPU_TESTS)
    set(CMAKE_ASC_ARCHITECTURES dav-3510 CACHE STRING "NPU architecture")
    find_package(ASC REQUIRED)
    project(asc_stl_experimental LANGUAGES ASC CXX)
else()
    project(asc_stl_experimental LANGUAGES CXX)
endif()

include("${CMAKE_CURRENT_SOURCE_DIR}/cmake/experimental_target.cmake")

include(CTest)
if(BUILD_TESTING)
    file(GLOB suite_files CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/test/*/CMakeLists.txt")
    foreach(suite IN LISTS suite_files)
        get_filename_component(suite_dir "${suite}" DIRECTORY)
        add_subdirectory("${suite_dir}")
    endforeach()
    foreach(language IN ITEMS 17 20)
        set(executable experimental_version_${language})
        add_executable(${executable} test/host_version.cpp)
        set_target_properties(${executable} PROPERTIES
            CXX_STANDARD ${language} CXX_STANDARD_REQUIRED ON CXX_EXTENSIONS OFF)
        target_link_libraries(${executable} PRIVATE asc_stl_experimental)
        add_test(NAME experimental.version.cxx${language} COMMAND ${executable})
    endforeach()
endif()
