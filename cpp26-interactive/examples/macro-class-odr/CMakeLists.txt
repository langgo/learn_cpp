cmake_minimum_required(VERSION 3.20)
project(MacroConfig LANGUAGES CXX)

option(CONFIG_EXTRA "Include the public extra field" OFF)
add_library(config STATIC library.cpp)
target_compile_features(config PUBLIC cxx_std_11)
target_compile_definitions(config PUBLIC FEATURE_EXTRA=$<BOOL:${CONFIG_EXTRA}>)

add_executable(app main.cpp)
target_link_libraries(app PRIVATE config)
