cmake_minimum_required(VERSION 3.20)
project(Count LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(core STATIC total.cpp)
target_compile_features(core PUBLIC cxx_std_20)

add_executable(app main.cpp)
target_link_libraries(app PRIVATE core)
