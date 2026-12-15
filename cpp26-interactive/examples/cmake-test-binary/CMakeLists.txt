cmake_minimum_required(VERSION 3.20)
project(RecoverySmoke LANGUAGES CXX)

enable_testing()
add_executable(recovery_smoke main.cpp recovery.cpp)
add_test(NAME recovery COMMAND recovery_smoke)
