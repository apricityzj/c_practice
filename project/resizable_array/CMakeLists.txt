cmake_minimum_required(VERSION 3.10)
project(resizable_array)

set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -finput-charset=UTF-8 -fexec-charset=UTF-8")

add_executable(main
    src/main.c
    src/resizable_array.c
)

target_include_directories(main PRIVATE src)
