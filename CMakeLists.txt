
cmake_minimum_required(VERSION 3.10)
project(JobScheduler VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(jobscheduler STATIC
    src/ThreadPool.cpp
    src/JobScheduler.cpp
)

target_include_directories(jobscheduler PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

add_executable(example examples/example_main.cpp)
target_link_libraries(example PRIVATE jobscheduler)
