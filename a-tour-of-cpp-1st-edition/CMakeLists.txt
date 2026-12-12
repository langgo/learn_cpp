cmake_minimum_required(VERSION 3.20)
project(a_tour_of_cpp_1st_edition LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(Threads REQUIRED)
enable_testing()

# 按小节编号和知识点命名的源文件都是可以单独编译的完整示例。
file(GLOB_RECURSE EXAMPLE_SOURCES CONFIGURE_DEPENDS
     "${CMAKE_CURRENT_SOURCE_DIR}/examples/*.cpp")

function(add_tour_example example_name)
    add_executable("${example_name}" ${ARGN})
    target_link_libraries("${example_name}" PRIVATE Threads::Threads)
    # 示例用 assert 自检，所有构建配置都保留断言。
    if(CMAKE_CXX_COMPILER_ID MATCHES "Clang|GNU")
        target_compile_options("${example_name}" PRIVATE
                               -Wall -Wextra -Wpedantic -Wshadow -Werror -UNDEBUG)
    elseif(MSVC)
        target_compile_options("${example_name}" PRIVATE /W4 /WX /utf-8 /UNDEBUG)
    endif()

    # 文件流等示例各用独立目录，批量运行时互不覆盖文件。
    file(MAKE_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/work/${example_name}")
    add_test(NAME "${example_name}" COMMAND "${example_name}")
    set_tests_properties("${example_name}" PROPERTIES
        WORKING_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/work/${example_name}"
        TIMEOUT 15)
endfunction()

foreach(example_source IN LISTS EXAMPLE_SOURCES)
    get_filename_component(example_name "${example_source}" NAME_WE)
    if(example_name MATCHES "^[0-9][0-9]_[0-9][0-9]")
        add_tour_example("${example_name}" "${example_source}")
    endif()
endforeach()

# 3.2 另提供真正的分离编译例子；两个翻译单元共同组成一个程序。
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/examples/03_modularity/multi_translation_unit_vector/vector_client.cpp")
    add_tour_example(03_02_multi_translation_unit_vector
        examples/03_modularity/multi_translation_unit_vector/vector_implementation.cpp
        examples/03_modularity/multi_translation_unit_vector/vector_client.cpp)
endif()
