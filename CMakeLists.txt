cmake_minimum_required(VERSION 3.10)

project(SG_CICT LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(sg_cict src/main.cc src/reserva.cc)

target_include_directories(sg_cict PRIVATE include)