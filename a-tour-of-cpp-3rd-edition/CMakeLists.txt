cmake_minimum_required(VERSION 3.20)
project(a_tour_of_cpp_3rd_edition LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(Threads REQUIRED)
enable_testing()

function(add_tour_example example_name)
    add_executable("${example_name}" ${ARGN})
    target_link_libraries("${example_name}" PRIVATE Threads::Threads)
    if(CMAKE_CXX_COMPILER_ID MATCHES "Clang|GNU")
        target_compile_options("${example_name}" PRIVATE
            -Wall -Wextra -Wpedantic -Wshadow -Werror -UNDEBUG)
    elseif(MSVC)
        target_compile_options("${example_name}" PRIVATE /W4 /WX /utf-8 /UNDEBUG)
    endif()
    file(MAKE_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/work/${example_name}")
    add_test(NAME "${example_name}" COMMAND "${example_name}")
    set_tests_properties("${example_name}" PROPERTIES
        WORKING_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/work/${example_name}"
        TIMEOUT 20)
endfunction()

file(GLOB_RECURSE EXAMPLE_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/examples/*.cpp")
set(STD_IMPORT_SOURCES)
foreach(example_source IN LISTS EXAMPLE_SOURCES)
    get_filename_component(example_name "${example_source}" NAME_WE)
    if(NOT example_name MATCHES "^[0-9][0-9]_[0-9][0-9]")
        continue()
    endif()
    file(READ "${example_source}" example_text)
    # 含模块导入的程序按下方步骤构建，要先生成它们需要的 BMI。
    if(example_text MATCHES "(^|\n)[ \t]*import[ \t]+")
        if(example_text MATCHES "(^|\n)[ \t]*import[ \t]+std[ \t]*;"
           AND NOT example_name MATCHES "^20_0[12]_")
            list(APPEND STD_IMPORT_SOURCES "${example_source}")
        endif()
        continue()
    endif()
    add_tour_example("${example_name}" "${example_source}")
    if(example_text MATCHES "#include[ \t]*<(execution|syncstream)>"
       AND CMAKE_CXX_COMPILER_ID MATCHES "Clang")
        # 当前 libc++ 使用并行算法和同步流时，需要开启实验库选项。
        target_compile_options("${example_name}" PRIVATE -fexperimental-library)
        target_link_options("${example_name}" PRIVATE -fexperimental-library)
    endif()
endforeach()

# CMake 配置时生成兼容副本；原源码改动后，也要重新配置来更新副本。
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS ${STD_IMPORT_SOURCES})

# 这组源码一起编译成一个程序；实现文件不单独作为可执行示例。
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/examples/03_modularity/header_units/user.cpp")
    add_tour_example(03_02_01_separate_translation_units
        examples/03_modularity/header_units/user.cpp
        examples/03_modularity/header_units/samples.cpp)
endif()

option(TOUR_BUILD_MODULES "Build named-module and header-unit examples with Clang" ON)
set(TOUR_STD_LLVM_ROOT "/opt/homebrew/opt/llvm@20" CACHE PATH
    "Installed LLVM root providing the official libc++ std.cppm")
set(TOUR_STD_MACOS_SDK "/Library/Developer/CommandLineTools/SDKs/MacOSX26.5.sdk"
    CACHE PATH "macOS SDK compatible with the selected LLVM standard-library module")
set(TOUR_STD_MACOS_MIN "26.0" CACHE STRING "Deployment target for the std module backend")
set(std_backend_available OFF)
if(APPLE AND EXISTS "${TOUR_STD_LLVM_ROOT}/share/libc++/v1/std.cppm"
   AND EXISTS "${TOUR_STD_LLVM_ROOT}/bin/clang++"
   AND EXISTS "${TOUR_STD_MACOS_SDK}")
    set(std_backend_available ON)
endif()
option(TOUR_BUILD_STD_MODULES "Build import std examples using installed official libc++ modules"
    ${std_backend_available})
option(TOUR_HEADER_COMPATIBILITY
    "Explicitly compile ordinary std-import examples through generated standard headers" OFF)

# 兼容副本放在构建目录，正式源码仍使用原书的 import std。
set(compatibility_dir "${CMAKE_CURRENT_BINARY_DIR}/compatibility")
file(MAKE_DIRECTORY "${compatibility_dir}")
set(compatibility_headers
    algorithm any array atomic barrier bit bitset cassert cctype cerrno cfenv cfloat charconv chrono
    cinttypes climits clocale cmath compare complex concepts condition_variable coroutine cstddef cstdint
    cstdio cstdlib cstring ctime deque exception execution expected filesystem format generator
    forward_list fstream functional future initializer_list iomanip ios iosfwd iostream istream iterator
    latch limits list map memory memory_resource mutex new numbers numeric optional
    ostream print queue random ranges ratio regex scope scoped_allocator semaphore set shared_mutex source_location
    span spanstream sstream stack stacktrace stdexcept stop_token streambuf string string_view syncstream system_error thread
    tuple type_traits typeindex typeinfo unordered_map unordered_set utility valarray variant vector version)
set(compatibility_header_text "#pragma once\n")
foreach(header IN LISTS compatibility_headers)
    string(APPEND compatibility_header_text "#if __has_include(<${header}>)\n#include <${header}>\n#endif\n")
endforeach()
file(GENERATE OUTPUT "${compatibility_dir}/tour_standard_headers.hpp"
    CONTENT "${compatibility_header_text}")

function(add_header_compatibility_program example_name source reason)
    file(READ "${source}" source_text)
    string(REPLACE "import std;" "#include \"tour_standard_headers.hpp\"" compatibility_text "${source_text}")
    set(compatibility_source "${compatibility_dir}/${example_name}.cpp")
    file(GENERATE OUTPUT "${compatibility_source}" CONTENT "${compatibility_text}")
    add_tour_example("${example_name}" "${compatibility_source}")
    get_filename_component(source_directory "${source}" DIRECTORY)
    target_include_directories("${example_name}" PRIVATE "${source_directory}")
    if(CMAKE_CXX_COMPILER_ID MATCHES "Clang")
        target_compile_options("${example_name}" PRIVATE -fexperimental-library)
        target_link_options("${example_name}" PRIVATE -fexperimental-library)
    endif()
    message(STATUS "${example_name}: explicit standard-header compatibility build (${reason})")
endfunction()

if(STD_IMPORT_SOURCES AND NOT TOUR_BUILD_STD_MODULES AND NOT TOUR_HEADER_COMPATIBILITY)
    message(FATAL_ERROR "These examples preserve import std. Enable the documented std-module backend or explicitly set TOUR_HEADER_COMPATIBILITY=ON.")
endif()

set(module_build_dir "${CMAKE_CURRENT_BINARY_DIR}/modules")
file(MAKE_DIRECTORY "${module_build_dir}")
file(MAKE_DIRECTORY "${module_build_dir}/bin")
set(module_strict_flags -std=c++23 -Wall -Wextra -Wpedantic -Wshadow -Werror -pthread)
separate_arguments(module_user_flags NATIVE_COMMAND "${CMAKE_CXX_FLAGS}")
string(TOUPPER "${CMAKE_BUILD_TYPE}" module_build_type)
separate_arguments(module_configuration_flags NATIVE_COMMAND "${CMAKE_CXX_FLAGS_${module_build_type}}")
list(APPEND module_strict_flags ${module_user_flags} ${module_configuration_flags})
set(module_source_flags ${module_strict_flags} -UNDEBUG)
if(CMAKE_CXX_COMPILER_ID STREQUAL "AppleClang")
    list(APPEND module_strict_flags -fcxx-modules)
    list(APPEND module_source_flags -fcxx-modules)
endif()

function(tour_object_stage_flags result)
    set(filtered)
    set(skip_next OFF)
    foreach(flag IN LISTS ARGN)
        if(skip_next)
            set(skip_next OFF)
        elseif(flag MATCHES "^(-D|-U|-I|-isystem|-iquote|-include|-imacros)$")
            set(skip_next ON)
        elseif(NOT flag MATCHES "^(-[DUI].+|-isystem.+|-iquote.+)$")
            list(APPEND filtered "${flag}")
        endif()
    endforeach()
    set("${result}" "${filtered}" PARENT_SCOPE)
endfunction()
tour_object_stage_flags(module_object_flags ${module_strict_flags})

if(TOUR_BUILD_MODULES OR TOUR_BUILD_STD_MODULES)
    add_custom_target(tour_module_interfaces)
endif()

# 同组程序共用一个接口构建目标；单独构建某个程序时，只先生成它需要的接口。
function(add_module_interface target_name)
    add_custom_target("${target_name}" DEPENDS ${ARGN})
    add_dependencies(tour_module_interfaces "${target_name}")
endfunction()

function(add_module_program example_name interface_target compiler source)
    set(program "${module_build_dir}/bin/${example_name}${CMAKE_EXECUTABLE_SUFFIX}")
    add_custom_command(OUTPUT "${program}"
        COMMAND "${compiler}" ${ARGN} -MD -MF "${program}.d" -MT "${program}"
            "${source}" -o "${program}"
        DEPENDS "${source}" ${module_dependencies}
        DEPFILE "${program}.d"
        WORKING_DIRECTORY "${module_build_dir}" VERBATIM)
    add_custom_target("${example_name}" ALL DEPENDS "${program}")
    add_dependencies("${example_name}" "${interface_target}")
    file(MAKE_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/work/${example_name}")
    add_test(NAME "${example_name}" COMMAND "${program}")
    set_tests_properties("${example_name}" PROPERTIES
        WORKING_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/work/${example_name}" TIMEOUT 20)
endfunction()

function(build_named_interface module_name interface)
    set(pcm "${module_build_dir}/${module_name}.pcm")
    set(object "${module_build_dir}/${module_name}.o")
    add_custom_command(OUTPUT "${pcm}"
        COMMAND "${CMAKE_CXX_COMPILER}" ${module_source_flags} ${ARGN}
            -MD -MF "${pcm}.d" -MT "${pcm}" --precompile "${interface}" -o "${pcm}"
        DEPENDS "${interface}" ${module_dependencies}
        DEPFILE "${pcm}.d"
        WORKING_DIRECTORY "${module_build_dir}" VERBATIM)
    # PCM 已处理过头文件和宏；转成对象文件时不再传 -UNDEBUG，避免无效选项警告。
    add_custom_command(OUTPUT "${object}"
        COMMAND "${CMAKE_CXX_COMPILER}" ${module_object_flags} ${ARGN}
            -c "${pcm}" -o "${object}"
        DEPENDS "${pcm}" ${module_dependencies}
        WORKING_DIRECTORY "${module_build_dir}" VERBATIM)
endfunction()

function(build_header_unit header_name header)
    add_custom_command(OUTPUT "${module_build_dir}/${header_name}.pcm"
        COMMAND "${CMAKE_CXX_COMPILER}" ${module_source_flags}
            -Wno-experimental-header-units -fmodule-header=user "${header}"
            -MD -MF "${module_build_dir}/${header_name}.pcm.d"
            -MT "${module_build_dir}/${header_name}.pcm"
            -o "${module_build_dir}/${header_name}.pcm"
        DEPENDS "${header}"
        DEPFILE "${module_build_dir}/${header_name}.pcm.d"
        WORKING_DIRECTORY "${module_build_dir}" VERBATIM)
endfunction()

set(appendix_sources "${CMAKE_CURRENT_SOURCE_DIR}/examples/20_standard_library_modules")
if(TOUR_BUILD_MODULES)
    if(NOT CMAKE_CXX_COMPILER_ID MATCHES "Clang")
        message(FATAL_ERROR "TOUR_BUILD_MODULES requires the documented Clang module backend. Set it OFF for ordinary examples.")
    endif()
    set(module_dependencies)
    build_named_interface(tour_facilities "${appendix_sources}/tour_facilities.cppm")
    add_module_interface(tour_facilities_interface "${module_build_dir}/tour_facilities.o")
    set(module_dependencies "${module_build_dir}/tour_facilities.pcm" "${module_build_dir}/tour_facilities.o")
    add_module_program(20_04_named_library_exports tour_facilities_interface "${CMAKE_CXX_COMPILER}"
        "${appendix_sources}/20_04_named_library_exports.cpp"
        ${module_source_flags} -fmodule-file=tour_facilities=${module_build_dir}/tour_facilities.pcm
        "${module_build_dir}/tour_facilities.o")

    set(module_dependencies)
    build_header_unit(header_values "${appendix_sources}/header_values.hpp")
    set(module_dependencies "${module_build_dir}/header_values.pcm")
    build_named_interface(tour_header "${appendix_sources}/tour_header.cppm"
        -Wno-experimental-header-units -fmodule-file=${module_build_dir}/header_values.pcm)
    add_module_interface(tour_header_interface "${module_build_dir}/tour_header.o")
    list(APPEND module_dependencies "${module_build_dir}/tour_header.pcm" "${module_build_dir}/tour_header.o")
    add_module_program(20_04_header_unit_reexport tour_header_interface "${CMAKE_CXX_COMPILER}"
        "${appendix_sources}/20_04_header_unit_reexport.cpp" ${module_source_flags}
        -Wno-experimental-header-units -fmodule-file=${module_build_dir}/header_values.pcm
        -fmodule-file=tour_header=${module_build_dir}/tour_header.pcm "${module_build_dir}/tour_header.o")

    set(module_dependencies)
    build_header_unit(advice_values "${appendix_sources}/advice_values.hpp")
    add_module_interface(tour_advice_header_unit "${module_build_dir}/advice_values.pcm")
    set(module_dependencies "${module_build_dir}/advice_values.pcm")
    add_module_program(20_05_header_unit_macro_visibility tour_advice_header_unit "${CMAKE_CXX_COMPILER}"
        "${appendix_sources}/20_05_header_unit_macro_visibility.cpp" ${module_source_flags}
        -Wno-experimental-header-units -fmodule-file=${module_build_dir}/advice_values.pcm)

    set(module_dependencies)
    set(samples_sources "${CMAKE_CURRENT_SOURCE_DIR}/examples/03_modularity/named_module")
    build_named_interface(tour_samples "${samples_sources}/tour_samples.cppm")
    add_module_interface(tour_samples_interface "${module_build_dir}/tour_samples.o")
    set(module_dependencies "${module_build_dir}/tour_samples.pcm" "${module_build_dir}/tour_samples.o")
    add_module_program(03_02_02_named_module_interface_user tour_samples_interface "${CMAKE_CXX_COMPILER}"
        "${samples_sources}/user.cpp" ${module_source_flags}
        -fmodule-file=tour_samples=${module_build_dir}/tour_samples.pcm "${module_build_dir}/tour_samples.o")
else()
    message(STATUS "Named-module and header-unit programs are disabled explicitly.")
endif()

if(TOUR_BUILD_STD_MODULES)
    if(NOT std_backend_available)
        message(FATAL_ERROR "Set TOUR_STD_LLVM_ROOT and TOUR_STD_MACOS_SDK to the documented installed std-module backend.")
    endif()
    set(std_compiler "${TOUR_STD_LLVM_ROOT}/bin/clang++")
    set(std_common_flags -std=c++23 -Wall -Wextra -Wpedantic -Wshadow -Werror -pthread
        ${module_user_flags} ${module_configuration_flags}
        -isysroot "${TOUR_STD_MACOS_SDK}" -mmacosx-version-min=${TOUR_STD_MACOS_MIN})
    tour_object_stage_flags(std_object_flags ${std_common_flags})
    set(std_source_flags ${std_common_flags} -UNDEBUG -fexperimental-library -stdlib=libc++ -nostdinc++
        -isystem "${TOUR_STD_LLVM_ROOT}/include/c++/v1")
    set(std_link_flags "-L${TOUR_STD_LLVM_ROOT}/lib/c++"
        "-Wl,-rpath,${TOUR_STD_LLVM_ROOT}/lib/c++")
    add_custom_command(OUTPUT "${module_build_dir}/std.pcm"
        COMMAND "${std_compiler}" ${std_source_flags} -Wno-reserved-module-identifier
            -MD -MF "${module_build_dir}/std.pcm.d" -MT "${module_build_dir}/std.pcm"
            --precompile "${TOUR_STD_LLVM_ROOT}/share/libc++/v1/std.cppm"
            -o "${module_build_dir}/std.pcm"
        DEPENDS "${TOUR_STD_LLVM_ROOT}/share/libc++/v1/std.cppm"
        DEPFILE "${module_build_dir}/std.pcm.d" VERBATIM)
    add_custom_command(OUTPUT "${module_build_dir}/std.o"
        COMMAND "${std_compiler}" ${std_object_flags} -c "${module_build_dir}/std.pcm"
            -o "${module_build_dir}/std.o"
        DEPENDS "${module_build_dir}/std.pcm" VERBATIM)
    add_custom_command(OUTPUT "${module_build_dir}/std.compat.pcm"
        COMMAND "${std_compiler}" ${std_source_flags} -Wno-reserved-module-identifier
            -MD -MF "${module_build_dir}/std.compat.pcm.d" -MT "${module_build_dir}/std.compat.pcm"
            -fmodule-file=std=${module_build_dir}/std.pcm --precompile
            "${TOUR_STD_LLVM_ROOT}/share/libc++/v1/std.compat.cppm"
            -o "${module_build_dir}/std.compat.pcm"
        DEPENDS "${module_build_dir}/std.pcm"
            "${TOUR_STD_LLVM_ROOT}/share/libc++/v1/std.compat.cppm"
        DEPFILE "${module_build_dir}/std.compat.pcm.d" VERBATIM)
    add_custom_command(OUTPUT "${module_build_dir}/std.compat.o"
        COMMAND "${std_compiler}" ${std_object_flags} -fmodule-file=std=${module_build_dir}/std.pcm
            -c "${module_build_dir}/std.compat.pcm" -o "${module_build_dir}/std.compat.o"
        DEPENDS "${module_build_dir}/std.compat.pcm" "${module_build_dir}/std.pcm" VERBATIM)
    add_module_interface(tour_std_interface "${module_build_dir}/std.o")
    add_module_interface(tour_std_compat_interface "${module_build_dir}/std.compat.o")
    add_dependencies(tour_std_compat_interface tour_std_interface)
    set(module_dependencies "${module_build_dir}/std.pcm" "${module_build_dir}/std.o")
    foreach(example_name IN ITEMS 20_01_import_std_without_macros 20_01_headers_and_named_module)
        add_module_program("${example_name}" tour_std_interface "${std_compiler}" "${appendix_sources}/${example_name}.cpp"
            ${std_source_flags} -fmodule-file=std=${module_build_dir}/std.pcm
            "${module_build_dir}/std.o" ${std_link_flags})
    endforeach()
    list(APPEND module_dependencies "${module_build_dir}/std.compat.pcm" "${module_build_dir}/std.compat.o")
    add_module_program(20_02_std_compat_global_c_names tour_std_compat_interface "${std_compiler}"
        "${appendix_sources}/20_02_std_compat_global_c_names.cpp" ${std_source_flags}
        -fmodule-file=std=${module_build_dir}/std.pcm
        -fmodule-file=std.compat=${module_build_dir}/std.compat.pcm
        "${module_build_dir}/std.o" "${module_build_dir}/std.compat.o" ${std_link_flags})

    foreach(source IN LISTS STD_IMPORT_SOURCES)
        get_filename_component(example_name "${source}" NAME_WE)
        file(READ "${source}" source_text)
        if(TOUR_HEADER_COMPATIBILITY)
            add_header_compatibility_program("${example_name}" "${source}" "requested with TOUR_HEADER_COMPATIBILITY")
        else()
            set(module_dependencies "${module_build_dir}/std.pcm" "${module_build_dir}/std.o")
            add_module_program("${example_name}" tour_std_interface "${std_compiler}" "${source}"
                ${std_source_flags} -fmodule-file=std=${module_build_dir}/std.pcm
                "${module_build_dir}/std.o" ${std_link_flags})
        endif()
    endforeach()
else()
    message(STATUS "import std programs need the documented official libc++ module backend and are disabled.")
    if(TOUR_HEADER_COMPATIBILITY)
        foreach(source IN LISTS STD_IMPORT_SOURCES)
            get_filename_component(example_name "${source}" NAME_WE)
            add_header_compatibility_program("${example_name}" "${source}" "requested without std-module backend")
        endforeach()
    endif()
endif()
