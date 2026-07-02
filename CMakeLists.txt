cmake_minimum_required(VERSION 3.10)

project(MyProject)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(hstring 
    src/main.cpp
    src/hstring.cpp
)

target_include_directories(hstring PUBLIC ${CMAKE_SOURCE_DIR}/include)