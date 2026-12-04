cmake_minimum_required(VERSION 3.20)

project(SSIcon)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(SSIcon WIN32 main.cpp)

target_link_libraries(SSIcon PRIVATE
        user32
)
target_link_options(SSIcon PRIVATE
        -static
        -static-libgcc
        -static-libstdc++
)