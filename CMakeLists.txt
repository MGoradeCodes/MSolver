cmake_minimum_required(VERSION 3.16)
project(MSolver LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)


set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)

# 1. Create the target first
add_executable(MSolver 
    src/main.cpp
    src/token.cpp
)

target_include_directories(MSolver PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)