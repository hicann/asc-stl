cmake_minimum_required(VERSION 3.22)
project(asc_stl_experimental LANGUAGES CXX)

add_library(asc_stl_experimental INTERFACE)
target_compile_features(asc_stl_experimental INTERFACE cxx_std_17)
# Look up the experimental <asc/...> headers before the baseline include tree.
target_include_directories(asc_stl_experimental INTERFACE
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
    "${CMAKE_CURRENT_SOURCE_DIR}/../include")

include(CTest)
if(BUILD_TESTING)
    foreach(language IN ITEMS 17 20)
        set(executable experimental_version_${language})
        add_executable(${executable} test/host_version.cpp)
        set_target_properties(${executable} PROPERTIES
            CXX_STANDARD ${language} CXX_STANDARD_REQUIRED ON CXX_EXTENSIONS OFF)
        target_link_libraries(${executable} PRIVATE asc_stl_experimental)
        add_test(NAME experimental.version.cxx${language} COMMAND ${executable})
    endforeach()
endif()
