cmake_minimum_required(VERSION 3.16)
project(Report LANGUAGES CXX)

add_executable(report main.cpp reset.cpp read_cache.cpp)
target_compile_features(report PRIVATE cxx_std_11)
set_target_properties(report PROPERTIES CXX_EXTENSIONS OFF)
set_source_files_properties(read_cache.cpp PROPERTIES SKIP_UNITY_BUILD_INCLUSION ON)
