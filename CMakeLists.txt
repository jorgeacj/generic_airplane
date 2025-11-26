cmake_minimum_required(VERSION 3.10)

project(generic_airplane)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(inc)

set(SOURCE_FILES
    src/main.cpp
)

add_executable(main ${SOURCE_FILES})

target_include_directories(main PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/inc)