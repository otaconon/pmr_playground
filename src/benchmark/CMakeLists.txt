file(GLOB_RECURSE SOURCES "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp")

add_executable(pmr_benchmark ${SOURCES})
include_directories(${CMAKE_SOURCE_DIR}/include)

FetchContent_MakeAvailable(GoogleBenchmark)
target_link_libraries(pmr_benchmark benchmark::benchmark)