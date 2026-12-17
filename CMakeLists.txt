cmake_minimum_required(VERSION 3.14)
project(scheduler CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Threads REQUIRED)

add_executable(exec src/main.cpp)
target_include_directories(exec PRIVATE include)
target_link_libraries(exec PRIVATE Threads::Threads)