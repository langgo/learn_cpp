cmake_minimum_required(VERSION 3.21)
project(TourMath VERSION 1.0.0 LANGUAGES CXX)
include(CTest)
# 提供生成可迁移包配置和版本文件的函数。
include(CMakePackageConfigHelpers)

add_library(tour_math STATIC src/tour_math.cpp)
# 实现采用 C++23，库的公共消费政策声明支持 C++11 及以后标准。
target_compile_features(tour_math PRIVATE cxx_std_23 INTERFACE cxx_std_11)
set_target_properties(tour_math PROPERTIES CXX_STANDARD 23 CXX_STANDARD_REQUIRED ON CXX_EXTENSIONS OFF)
# 构建时使用源码目录；安装后只暴露相对安装前缀的 include 目录。
target_include_directories(tour_math PUBLIC
  "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>"
  "$<INSTALL_INTERFACE:include>")
if(BUILD_TESTING)
  add_executable(smoke src/test.cpp)
  target_link_libraries(smoke PRIVATE tour_math)
  target_compile_features(smoke PRIVATE cxx_std_23)
  set_target_properties(smoke PROPERTIES CXX_STANDARD 23 CXX_STANDARD_REQUIRED ON CXX_EXTENSIONS OFF)
  add_test(NAME smoke COMMAND smoke)
endif()

if(CMAKE_CXX_COMPILER_ID MATCHES "Clang|GNU")
    target_compile_options(tour_math PRIVATE -Wall -Wextra -Wpedantic)
    if(BUILD_TESTING)
        target_compile_options(smoke PRIVATE -Wall -Wextra -Wpedantic)
    endif()
endif()

set(package_dir lib/cmake/TourMath)
# 从 .in 模板生成安装后供 find_package 使用的配置。
configure_package_config_file(TourMathConfig.cmake.in
  "${CMAKE_CURRENT_BINARY_DIR}/TourMathConfig.cmake"
  INSTALL_DESTINATION "${package_dir}")
# 版本匹配政策与 ABI 兼容性是两件事。
write_basic_package_version_file(
  "${CMAKE_CURRENT_BINARY_DIR}/TourMathConfigVersion.cmake"
  COMPATIBILITY SameMajorVersion)
# 把库加入导出集合，并安装它的二进制与公开头文件。
install(TARGETS tour_math EXPORT TourMathTargets ARCHIVE DESTINATION lib)
install(FILES include/tour_math.hpp DESTINATION include)
# 下游将通过 TourMath::tour_math 引用导出的目标。
install(EXPORT TourMathTargets NAMESPACE TourMath:: DESTINATION "${package_dir}")
install(FILES
  "${CMAKE_CURRENT_BINARY_DIR}/TourMathConfig.cmake"
  "${CMAKE_CURRENT_BINARY_DIR}/TourMathConfigVersion.cmake"
  DESTINATION "${package_dir}")

# 下一章使用这些安装规则生成 TGZ 分发包。
set(CPACK_GENERATOR TGZ)
set(CPACK_PACKAGE_VERSION ${PROJECT_VERSION})
set(CPACK_PACKAGE_FILE_NAME "tour-math-${PROJECT_VERSION}")
set(CPACK_INCLUDE_TOPLEVEL_DIRECTORY OFF)
include(CPack)
