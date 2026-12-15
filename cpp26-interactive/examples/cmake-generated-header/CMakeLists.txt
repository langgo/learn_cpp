cmake_minimum_required(VERSION 3.20)
project(Quota LANGUAGES CXX)

set(input "${CMAKE_CURRENT_SOURCE_DIR}/quota.input")
set(output "${CMAKE_CURRENT_BINARY_DIR}/quota.hpp")

add_custom_command(
  OUTPUT "${output}"
  COMMAND "${CMAKE_COMMAND}" -E copy "${input}" "${output}"
  DEPENDS "${input}"
  VERBATIM
)

add_executable(quota main.cpp read.cpp "${output}")
target_compile_features(quota PRIVATE cxx_std_17)
set_target_properties(quota PROPERTIES CXX_EXTENSIONS OFF)
target_include_directories(quota PRIVATE "${CMAKE_CURRENT_BINARY_DIR}")
