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

# Copyright 2026 湖北多样性算力应用创新研究院. Licensed under Apache-2.0.
cmake_minimum_required(VERSION 3.16)
set(CMAKE_ASC_ARCHITECTURES "dav-3510" CACHE STRING "NPU architecture")
find_package(ASC REQUIRED)
project(asc_stl_atomic_hardware LANGUAGES ASC CXX)
set(ASC_STL_INCLUDE_DIR "" CACHE PATH "ASC-STL include directory")
set(ASC_STL_CXX_STANDARD "17" CACHE STRING "C++ language mode")
set(common_includes "${ASC_STL_INCLUDE_DIR}" "${ASCEND_CANN_PACKAGE_LINUX_PATH}/asc"
                    "${ASCEND_CANN_PACKAGE_LINUX_PATH}/asc/include" "$ENV{ASCEND_HOME_PATH}/include")
add_executable(asc_stl_atomic_simd kernel_simd.asc main.cpp)
set_target_properties(asc_stl_atomic_simd PROPERTIES LINKER_LANGUAGE ASC)
target_compile_features(asc_stl_atomic_simd PRIVATE cxx_std_${ASC_STL_CXX_STANDARD})
target_compile_definitions(asc_stl_atomic_simd PRIVATE asc_stl_lib_test_atomic_simd=1)
target_compile_options(asc_stl_atomic_simd PRIVATE $<$<COMPILE_LANGUAGE:ASC>:--npu-arch=${CMAKE_ASC_ARCHITECTURES} -std=c++${ASC_STL_CXX_STANDARD} -Werror>)
target_include_directories(asc_stl_atomic_simd PRIVATE ${common_includes})
add_executable(asc_stl_atomic_simt kernel_simt.asc main.cpp)
set_target_properties(asc_stl_atomic_simt PROPERTIES LINKER_LANGUAGE ASC)
target_compile_features(asc_stl_atomic_simt PRIVATE cxx_std_${ASC_STL_CXX_STANDARD})
target_compile_options(asc_stl_atomic_simt PRIVATE $<$<COMPILE_LANGUAGE:ASC>:--npu-arch=${CMAKE_ASC_ARCHITECTURES} --enable-simt -std=c++${ASC_STL_CXX_STANDARD} -Werror -Wno-error=ignored-attributes>)
target_include_directories(asc_stl_atomic_simt PRIVATE ${common_includes})
