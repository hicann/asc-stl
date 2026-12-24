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

include_guard(GLOBAL)

add_library(asc_stl_experimental INTERFACE)
target_compile_features(asc_stl_experimental INTERFACE cxx_std_17)
set(_experimental_root "${CMAKE_CURRENT_LIST_DIR}/..")
target_include_directories(asc_stl_experimental INTERFACE
    "${_experimental_root}/include"
    ${ASC_STL_EXPERIMENTAL_DEPENDENCIES}
    "${_experimental_root}/../include")
unset(_experimental_root)

if(CMAKE_ASC_COMPILER_LOADED)
    # Compile device code through the public aggregate header. No device or runtime link is needed.
    function(asc_stl_probe_indexed_access)
        set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)
        list(APPEND CMAKE_TRY_COMPILE_PLATFORM_VARIABLES CMAKE_ASC_ARCHITECTURES CMAKE_ASC_STANDARD
            CMAKE_AR CMAKE_RANLIB CMAKE_ASC_COMPILER_AR)
        set(probe_includes "${ASC_STL_EXPERIMENTAL_DEPENDENCIES};$ENV{ASCEND_HOME_PATH}/include")
        set(probe_dir "${CMAKE_CURRENT_BINARY_DIR}/CMakeFiles/asc_stl_tensor_api")
        set(source "${CMAKE_CURRENT_FUNCTION_LIST_DIR}/probe_te_indexed_access.asc")
        set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${source}")
        try_compile(has_indexed_access "${probe_dir}" "${source}"
            CMAKE_FLAGS "-DCMAKE_MODULE_PATH:STRING=${CMAKE_MODULE_PATH}"
                        "-DINCLUDE_DIRECTORIES:STRING=${probe_includes}"
            COMPILE_DEFINITIONS --asc-aicore-lang --npu-arch=dav-3510
            OUTPUT_VARIABLE probe_log)
        file(WRITE "${probe_dir}/probe.log" "${probe_log}")
        if(has_indexed_access)
            target_compile_definitions(asc_stl_experimental INTERFACE
                $<$<COMPILE_LANGUAGE:ASC>:asc_stl_lib_experimental_has_te_indexed_access=1>)
            message(STATUS "ASC-STL: Tensor API load_gather/store_scatter available")
        else()
            message(STATUS "ASC-STL: using asc_gather/asc_scatter (see ${probe_dir}/probe.log)")
        endif()
        # The SDK and overlay headers may change between configure runs.
        unset(has_indexed_access CACHE)
    endfunction()
    asc_stl_probe_indexed_access()
endif()
