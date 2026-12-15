cmake_minimum_required(VERSION 3.20)
project(StaticQuota LANGUAGES CXX)

add_library(policy STATIC policy.cpp)
add_library(quota STATIC quota.cpp)
target_link_libraries(quota PRIVATE policy)

add_executable(app main.cpp)
target_link_libraries(app PRIVATE quota)
