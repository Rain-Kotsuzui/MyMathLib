cmake_minimum_required(VERSION 3.10)
project(AutoDiffProject)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

file(GLOB SRC_FILES "src/*.cpp")
add_library(AutoDiff STATIC ${SRC_FILES})
target_include_directories(AutoDiff PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)


add_executable(autodiff_test test.cpp)
target_link_libraries(autodiff_test PRIVATE AutoDiff)

if(NOT CMAKE_PROJECT_NAME STREQUAL PROJECT_NAME)
    set_target_properties(autodiff_test PROPERTIES EXCLUDE_FROM_ALL TRUE)
endif()