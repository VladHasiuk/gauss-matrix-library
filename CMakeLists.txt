cmake_minimum_required(VERSION 3.10)
project(gauss_matrix_library LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Release)
endif()

# Вихідні файли в UTF-8 (кирилиця в рядках): для MSVC потрібен прапорець /utf-8
if(MSVC)
  add_compile_options(/utf-8)
endif()

# Бібліотека: динамічні матриці + метод Гаусса
add_library(gauss_matrix STATIC src/matrix.cpp src/gauss.cpp)
target_include_directories(gauss_matrix PUBLIC src)

# Консольний застосунок (меню, автотести, заміри швидкодії)
add_executable(matrix_gauss app/main.cpp)
target_link_libraries(matrix_gauss PRIVATE gauss_matrix)

# Приклад використання бібліотеки
add_executable(example examples/example.cpp)
target_link_libraries(example PRIVATE gauss_matrix)
