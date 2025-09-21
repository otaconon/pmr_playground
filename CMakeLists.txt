cmake_minimum_required (VERSION 3.23)

project ("pmr_playground")

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(MSVC)
    add_compile_options(/MP)
endif()

include(dependencies.cmake)

set(CMAKE_CONFIGURATION_TYPES "Debug;Release" CACHE STRING "" FORCE)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)

add_subdirectory("src/linked_lists")
add_subdirectory("src/test")
add_subdirectory("src/benchmark")