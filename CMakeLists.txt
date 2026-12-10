cmake_minimum_required(VERSION 3.14)
project(expression_translator LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

enable_testing()

add_subdirectory(src)
add_subdirectory(app)
add_subdirectory(tests)