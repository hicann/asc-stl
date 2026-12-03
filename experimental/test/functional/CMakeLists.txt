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
