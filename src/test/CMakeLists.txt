file(GLOB_RECURSE SOURCES "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp")

add_executable(pmr_test ${SOURCES})
include_directories(${CMAKE_SOURCE_DIR}/include)

FetchContent_MakeAvailable(GoogleTest)
target_link_libraries(pmr_test GTest::gtest_main)