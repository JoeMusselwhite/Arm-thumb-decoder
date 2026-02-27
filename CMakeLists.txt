cmake_minimum_required(VERSION 3.15)
project(ArmThumbDecoder LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(thumb_decoder src/main.cpp)

target_compile_options(thumb_decoder PRIVATE -Wall -Wextra -O2)