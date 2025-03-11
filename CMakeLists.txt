cmake_minimum_required(VERSION 3.14)
project(se-cpp-prog-quat-de1v24)

set(CMAKE_CXX_STANDARD 23)

add_subdirectory(googletest)

add_executable(se-cpp-prog-quat-de1v24
        src/main.cpp
        src/quat.cpp
        include/quat.h
)

include_directories(include)

add_executable(test
        include/quat.h
        src/quat.cpp
        test/tests.cpp
)

target_link_libraries(test gtest)