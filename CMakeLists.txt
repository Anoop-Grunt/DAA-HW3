

cmake_minimum_required(VERSION 3.20)

project(MultiExecutables LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(1 1.cc)
set_target_properties(1 PROPERTIES OUTPUT_NAME "1.out")

