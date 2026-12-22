cmake_minimum_required(VERSION 3.16)
project(MSolver VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(MSolver src/MSolver.cpp)
add_library(MSolver::MSolver ALIAS MSolver)

target_include_directories(MSolver PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

if(CMAKE_PROJECT_NAME STREQUAL PROJECT_NAME)
    add_executable(MSolver_cli src/main.cpp)
    target_link_libraries(MSolver_cli PRIVATE MSolver)
endif()

include(CTest)

if(BUILD_TESTING AND CMAKE_PROJECT_NAME STREQUAL PROJECT_NAME)
    add_executable(MSolver_tests tests/MSolver_tests.cpp)
    target_link_libraries(MSolver_tests PRIVATE MSolver)

    add_test(NAME MSolver_Tests COMMAND MSolver_tests)
endif()
