cmake_minimum_required(VERSION 3.10)

project(SG_CICT LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

#Ejecutable del programa principal
add_executable(sg_cict src/main.cc src/reserva.cc)
target_include_directories(sg_cict PRIVATE include)

#Ejecutable de la prueba de clase reserva
add_executable(reserva_clase_test tests/reserva_clase_test.cc src/reserva.cc)
target_include_directories(reserva_clase_test PRIVATE include)

# GOOGLE TEST
find_package(GTest REQUIRED)
enable_testing()

add_executable(reserva_gtest
    tests/reserva_gtest.cc
    src/reserva.cc
)

target_include_directories(reserva_gtest PRIVATE include)

target_link_libraries(reserva_gtest PRIVATE GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(reserva_gtest)

target_sources(sg_cict PRIVATE src/politicas_reserva.cc)

target_sources(reserva_gtest PRIVATE
    src/politicas_reserva.cc
    tests/politicas_reserva_gtest.cc
)