# 让生成的头文件跟随输入更新

构建把 `quota.input` 复制成构建目录里的 `quota.hpp`。`read.cpp` 包含这个生成头。用 `OUTPUT` 声明生成文件，放入目标的源文件列表。用 `DEPENDS` 声明生成命令读取的文件。

从互动教程目录复制示例，再修改副本。以下命令使用 CMake 的 Unix Makefiles 生成器和支持 C++17 的 Clang。

```bash
lesson_scratch=.agents/cmake-generated-header
mkdir -p "$lesson_scratch/sources"
cp examples/cmake-generated-header/{CMakeLists.txt,quota.input,read.hpp,read.cpp,main.cpp} \
  "$lesson_scratch/sources/"
cmake -G "Unix Makefiles" -S "$lesson_scratch/sources" -B "$lesson_scratch/build" \
  -DCMAKE_CXX_COMPILER=clang++ -DCMAKE_CXX_FLAGS='-Wall -Wextra -pedantic'
cmake --build "$lesson_scratch/build" --verbose
"$lesson_scratch/build/quota"
```

第一次输出 `5`。把 `.agents/cmake-generated-header/sources/quota.input` 中的 `5` 改为 `8`，使输入文件比已有的生成头新。重复构建和运行命令，输出会变成 `8`。构建日志依次出现生成 `quota.hpp`、重新编译 `read.cpp`、重新链接。

比较另一份独立副本。初始的 `quota.input` 保持 5，从 `CMakeLists.txt` 去掉 `DEPENDS "${input}"`，重新配置到不同的构建目录。干净构建仍生成头并输出 5。输入改为 8 后再做增量构建，生成头仍旧，程序依然输出 5。把路径写在命令实参里不会替代文件依赖。

## 记录生成脚本实际读到的依赖

这次由 `which.txt` 决定生成器读取哪个数据文件。CMake 用 `DEPENDS` 跟踪入口和脚本，用 `DEPFILE` 读取脚本本次实际发现的输入。运行命令前回到教程目录。

```bash
lesson_discovery=.agents/cmake-generated-header/depfile
mkdir -p "$lesson_discovery/sources"
cp examples/cmake-generated-header/{main.cpp,read.cpp,read.hpp} "$lesson_discovery/sources/"
printf 'tier.input\n' > "$lesson_discovery/sources/which.txt"
cat > "$lesson_discovery/sources/generate.cmake" <<'CMAKE'
file(READ "${which}" name)
string(STRIP "${name}" name)
get_filename_component(source_dir "${which}" DIRECTORY)
get_filename_component(build_dir "${header}" DIRECTORY)
set(input "${source_dir}/${name}")
file(READ "${input}" text)
file(WRITE "${header}" "${text}")
file(RELATIVE_PATH relative_input "${build_dir}" "${input}")
file(WRITE "${depfile}" "quota.hpp: ${relative_input}\n")
CMAKE
cat > "$lesson_discovery/sources/CMakeLists.txt" <<'CMAKE'
cmake_minimum_required(VERSION 3.20)
project(Quota LANGUAGES CXX)
set(which "${CMAKE_CURRENT_SOURCE_DIR}/which.txt")
set(generator "${CMAKE_CURRENT_SOURCE_DIR}/generate.cmake")
set(header "${CMAKE_CURRENT_BINARY_DIR}/quota.hpp")
set(depfile "${CMAKE_CURRENT_BINARY_DIR}/quota.d")
if(FOLLOW_INPUTS)
  set(discovered DEPFILE "${depfile}")
endif()
add_custom_command(OUTPUT "${header}"
  COMMAND "${CMAKE_COMMAND}" "-Dwhich=${which}" "-Dheader=${header}"
    "-Ddepfile=${depfile}" -P "${generator}"
  DEPENDS "${which}" "${generator}"
  ${discovered}
  VERBATIM)
add_executable(quota main.cpp read.cpp "${header}")
target_compile_features(quota PRIVATE cxx_std_17)
target_include_directories(quota PRIVATE "${CMAKE_CURRENT_BINARY_DIR}")
CMAKE

for mode in OFF ON; do
  printf 'constexpr int quota_value = 5;\n' > "$lesson_discovery/sources/tier.input"
  cmake -S "$lesson_discovery/sources" -B "$lesson_discovery/$mode" \
    -G 'Unix Makefiles' -DCMAKE_CXX_COMPILER=clang++ -DFOLLOW_INPUTS="$mode"
  cmake --build "$lesson_discovery/$mode" --clean-first
  "$lesson_discovery/$mode/quota"
  printf 'constexpr int quota_value = 8;\n' > "$lesson_discovery/sources/tier.input"
  cmake --build "$lesson_discovery/$mode" --verbose
  "$lesson_discovery/$mode/quota"
done
```

两次干净构建都输出 `5`。只改 `tier.input` 后，关闭依赖文件读取的构建仍输出 `5`。启用后，CMake 从 `quota.d` 读到生成头依赖这个数据文件，运行脚本并重新编译 `read.cpp`，输出 `8`。命令生成的依赖文件使用 Make 规则的格式。这里的相对路径基于当前构建目录。[CMake 的 DEPFILE 选项](https://cmake.org/cmake/help/latest/command/add_custom_command.html#command:add_custom_command)

## 新增源文件进入目标清单

以下命令从教程目录运行，在实验副本中复现一次新增实现文件后的增量构建。

```bash
mkdir -p .agents/cmake-source-list/run/extensions
cd .agents/cmake-source-list/run
cat > CMakeLists.txt <<'CMAKE'
cmake_minimum_required(VERSION 3.16)
project(Report LANGUAGES CXX)
file(GLOB extras extensions/*.cpp)
add_executable(report main.cpp ${extras})
CMAKE
printf '%s\n' '#include <iostream>' 'int main() { std::cout << 3 << "\n"; }' > main.cpp
cmake -S . -B build
cmake --build build
./build/report
printf '%s\n' 'int extension_limit() { return 7; }' > extensions/limit.cpp
printf '%s\n' '#include <iostream>' 'int extension_limit();' \
  'int main() { std::cout << extension_limit() << "\n"; }' > main.cpp
cmake --build build
```

首次输出 `3`。第二次编译了更新的 `main.cpp`，但链接找不到 `extension_limit()`。普通 `file(GLOB ...)` 在初次配置时得到了空清单。构建规则未包括后来新增的文件。

```bash
cat >> CMakeLists.txt <<'CMAKE'
target_sources(report PRIVATE extensions/limit.cpp)
CMAKE
cmake --build build
./build/report
```

修改 CMake 文件后，构建先重新生成规则，再编译 `limit.cpp` 并链接。输出 `7`。日常维护可直接把源文件列在 `add_executable` 或 `target_sources` 中。

## 保留脚本启动时的变量

模板中同时保留构建阶段与启动阶段的配置。从教程目录建立实验副本。

```bash
mkdir -p .agents/cmake-script-variables/run
cd .agents/cmake-script-variables/run
cat > launch.sh.in <<'SCRIPT'
printf '%s\n' 'stage=@STAGE@' "report_dir=${REPORT_DIR}"
SCRIPT
cat > CMakeLists.txt <<'CMAKE'
cmake_minimum_required(VERSION 3.20)
project(ReportLaunch NONE)
set(STAGE nightly)
set(REPORT_DIR /staging/out)
configure_file(launch.sh.in launch.sh)
configure_file(launch.sh.in launch-runtime.sh @ONLY)
CMAKE
cmake -S . -B build
REPORT_DIR=/runtime/out bash build/launch.sh
REPORT_DIR=/runtime/out bash build/launch-runtime.sh
```

第一版输出 `stage=nightly` 和 `report_dir=/staging/out`。第二版保留了 `${REPORT_DIR}`，启动时从环境读取，目录变为 `/runtime/out`。

## 改变探针选项后重新检查能力

配置时的 `check_cxx_source_compiles` 记录结果。三次配置复用同一个构建目录，只在第三次显式清掉缓存结果。

```bash
mkdir -p .agents/cmake-generated-header
lesson_probe=$(mktemp -d .agents/cmake-generated-header/compile-check.XXXXXX)
cat > "$lesson_probe/main.cpp" <<'CPP'
#include <iostream>
int main() {
#ifdef QUOTA_ENABLED
    std::cout << "enabled\n";
#else
    std::cout << "disabled\n";
#endif
}
CPP
cat > "$lesson_probe/CMakeLists.txt" <<'CMAKE'
cmake_minimum_required(VERSION 3.20)
project(QuotaCheck LANGUAGES CXX)
include(CheckCXXSourceCompiles)
option(EXPOSE_QUOTA "Provide a tested macro" OFF)
option(RECHECK "Reevaluate the detection result" OFF)
if(EXPOSE_QUOTA)
    set(CMAKE_REQUIRED_DEFINITIONS -DQUOTA_ENABLED)
endif()
if(RECHECK)
    unset(HAS_QUOTA CACHE)
endif()
check_cxx_source_compiles([=[
#ifndef QUOTA_ENABLED
#error missing macro
#endif
int main() {}
]=] HAS_QUOTA)
add_executable(probe main.cpp)
if(HAS_QUOTA)
    target_compile_definitions(probe PRIVATE QUOTA_ENABLED)
endif()
CMAKE
for lesson_case in OFF:OFF ON:OFF ON:ON; do
  lesson_expose=${lesson_case%:*}
  lesson_recheck=${lesson_case#*:}
  cmake -S "$lesson_probe" -B "$lesson_probe/build" \
    -DCMAKE_CXX_COMPILER=clang++ -DEXPOSE_QUOTA="$lesson_expose" -DRECHECK="$lesson_recheck"
  cmake --build "$lesson_probe/build"
  "$lesson_probe/build/probe"
done
```

第一次检查失败，应用输出 `disabled`。第二次给探针提供宏，但仍使用缓存的失败结果，应用继续输出 `disabled`。第三次清掉 `HAS_QUOTA` 后，配置重新试编译，成功后才让应用启用该宏，输出 `enabled`。[CMake 编译探针](https://cmake.org/cmake/help/latest/module/CheckCXXSourceCompiles.html)

## 用链接探针检查声明背后的实现

头文件声明能通过编译，调用还需要在链接时找到实现。这个实验先把实现放进独立静态库，再分别检查生成静态归档、链接可执行程序和链接所需库的结果。从教程目录运行。

```bash
mkdir -p .agents/cmake-generated-header
lesson_probe=$(mktemp -d .agents/cmake-generated-header/link-check.XXXXXX)
lesson_probe=$(cd "$lesson_probe" && pwd)
cat > "$lesson_probe/main.cpp" <<'CPP'
#include <iostream>
int quota();
int main() { std::cout << quota() << '\n'; }
CPP
printf '%s\n' 'int quota() { return 27; }' > "$lesson_probe/quota.cpp"
clang++ -c "$lesson_probe/quota.cpp" -o "$lesson_probe/quota.o"
ar rcs "$lesson_probe/libquota.a" "$lesson_probe/quota.o"
cat > "$lesson_probe/CMakeLists.txt" <<'CMAKE'
cmake_minimum_required(VERSION 3.20)
project(QuotaLink LANGUAGES CXX)
include(CheckCXXSourceCompiles)
set(quota_probe "int quota(); int main() { return quota(); }")
set(quota_lib "${CMAKE_CURRENT_SOURCE_DIR}/libquota.a")
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)
check_cxx_source_compiles("${quota_probe}" COMPILES_TO_ARCHIVE)
set(CMAKE_TRY_COMPILE_TARGET_TYPE EXECUTABLE)
check_cxx_source_compiles("${quota_probe}" LINKS_WITHOUT_PROVIDER)
set(CMAKE_REQUIRED_LIBRARIES "${quota_lib}")
check_cxx_source_compiles("${quota_probe}" LINKS_WITH_PROVIDER)
unset(CMAKE_REQUIRED_LIBRARIES)

add_executable(quota_without_provider EXCLUDE_FROM_ALL main.cpp)
add_executable(quota_report main.cpp)
target_link_libraries(quota_report PRIVATE "${quota_lib}")
CMAKE
cmake -S "$lesson_probe" -B "$lesson_probe/build" -DCMAKE_CXX_COMPILER=clang++
if cmake --build "$lesson_probe/build" --target quota_without_provider; then
  printf '%s\n' '意外链接成功' >&2
  exit 1
fi
cmake --build "$lesson_probe/build" --target quota_report
"$lesson_probe/build/quota_report"
```

`COMPILES_TO_ARCHIVE` 成功，静态归档可以保留尚未解析的外部符号。切回可执行程序探针后，`LINKS_WITHOUT_PROVIDER` 失败。将库加入 `CMAKE_REQUIRED_LIBRARIES` 后，`LINKS_WITH_PROVIDER` 成功。这个变量只影响探针。应用目标 `quota_without_provider` 仍因缺少 `quota()` 定义而链接失败。`quota_report` 显式链接实现，启动输出 `27`。[检查模块](https://cmake.org/cmake/help/latest/module/CheckCXXSourceCompiles.html) · [探针目标类型](https://cmake.org/cmake/help/latest/variable/CMAKE_TRY_COMPILE_TARGET_TYPE.html)

## 生成工具重编后，输出和参数怎样更新

`$<TARGET_FILE:quota>` 提供生成工具的路径，并安排工具先于生成命令构建。要在工具重新链接后重新运行生成命令，把目标名加入 `DEPENDS`。生成命令接收参数时，`COMMAND_EXPAND_LISTS` 可把带分号的列表拆成多个参数，`VERBATIM` 负责将最终参数正确传给程序。

从教程目录创建三份构建目录。工具会把编译进程序的版本和实际收到的参数写入文本。

```bash
mkdir -p .agents/cmake-generated-header
lesson_probe=$(mktemp -d .agents/cmake-generated-header/generator-tool.XXXXXX)
cat > "$lesson_probe/quota.cpp" <<'CPP'
#include <fstream>
int main(int argc, char** argv) {
    if (argc < 2) return 1;
    std::ofstream report(argv[1]);
    report << 7;
    for (int i = 2; i < argc; ++i) report << " | " << argv[i];
    report << '\n';
    return report ? 0 : 1;
}
CPP
cat > "$lesson_probe/CMakeLists.txt" <<'CMAKE'
cmake_minimum_required(VERSION 3.20)
project(QuotaGenerate LANGUAGES CXX)
add_executable(quota quota.cpp)
set(report "${CMAKE_CURRENT_BINARY_DIR}/quota.txt")
set(labels "warn;debug")
if(TRACK_TOOL)
    list(APPEND rules DEPENDS quota)
endif()
if(SPLIT_LABELS)
    list(APPEND rules COMMAND_EXPAND_LISTS)
endif()
add_custom_command(OUTPUT "${report}"
    COMMAND "$<TARGET_FILE:quota>" "${report}" "${labels}"
    ${rules} VERBATIM)
add_custom_target(report ALL DEPENDS "${report}")
CMAKE
for lesson_mode in order tracked split; do
  lesson_track=OFF
  lesson_split=OFF
  if [ "$lesson_mode" != order ]; then lesson_track=ON; fi
  if [ "$lesson_mode" = split ]; then lesson_split=ON; fi
  cmake -S "$lesson_probe" -B "$lesson_probe/$lesson_mode" \
    -DCMAKE_CXX_COMPILER=clang++ -DTRACK_TOOL="$lesson_track" -DSPLIT_LABELS="$lesson_split"
  cmake --build "$lesson_probe/$lesson_mode"
  cat "$lesson_probe/$lesson_mode/quota.txt"
done
python3 - "$lesson_probe" <<'PY'
import os
from pathlib import Path
import sys
import time

root = Path(sys.argv[1])
earlier = int(time.time()) - 5
for mode in ("order", "tracked", "split"):
    for path in (root / mode / "quota", root / mode / "quota.txt",
                 *list((root / mode).rglob("quota.cpp.o"))):
        os.utime(path, (earlier, earlier))
tool = root / "quota.cpp"
tool.write_text(tool.read_text().replace("report << 7", "report << 9"))
PY
for lesson_mode in order tracked split; do
  cmake --build "$lesson_probe/$lesson_mode"
  cat "$lesson_probe/$lesson_mode/quota.txt"
done
```

首次构建分别输出 `7 | warn;debug`、`7 | warn;debug`、`7 | warn | debug`。重编工具后，第一个报告保持 `7 | warn;debug`，其他两个更新为 `9 | warn;debug` 和 `9 | warn | debug`。时间戳设置让实验也适用于按秒比较文件时间的构建环境。[CMake 生成命令](https://cmake.org/cmake/help/latest/command/add_custom_command.html)
## 配置阶段写出的头文件与子目录宏

同一个工程检查两个先后关系。先确认配额头何时写出，再比较父目录定义宏发生在处理子目录之前还是之后。

```bash
mkdir -p .agents/cmake-generated-header
lesson_probe=$(mktemp -d .agents/cmake-generated-header/configure-stage.XXXXXX)
lesson_probe=$(cd "$lesson_probe" && pwd)
mkdir "$lesson_probe/child"
cat > "$lesson_probe/main.cpp" <<'CPP'
#include "quota.hpp"
#include <iostream>
int main() {
#ifdef AUDITED
    std::cout << QUOTA << " 1\n";
#else
    std::cout << QUOTA << " 0\n";
#endif
}
CPP
cat > "$lesson_probe/child/CMakeLists.txt" <<'CMAKE'
add_executable(child_report ../main.cpp)
target_include_directories(child_report PRIVATE "${CMAKE_BINARY_DIR}")
target_compile_options(child_report PRIVATE -Wall -Wextra -Wpedantic)
install(TARGETS child_report RUNTIME DESTINATION bin)
CMAKE
cat > "$lesson_probe/CMakeLists.txt" <<'CMAKE'
cmake_minimum_required(VERSION 3.20)
project(QuotaStages LANGUAGES CXX)
set(header "${CMAKE_CURRENT_BINARY_DIR}/quota.hpp")
if(WRITE_DURING_CONFIGURE)
    file(CONFIGURE OUTPUT "${header}" CONTENT "#define QUOTA 17\n")
else()
    file(GENERATE OUTPUT "${header}" CONTENT "#define QUOTA 17\n")
endif()
file(READ "${header}" quota_contents)
message(STATUS "Configured: ${quota_contents}")
if(DEFINE_BEFORE_CHILD)
    add_compile_definitions(AUDITED)
endif()
add_subdirectory(child)
if(NOT DEFINE_BEFORE_CHILD)
    add_compile_definitions(AUDITED)
endif()
add_executable(report main.cpp)
target_include_directories(report PRIVATE "${CMAKE_CURRENT_BINARY_DIR}")
target_compile_options(report PRIVATE -Wall -Wextra -Wpedantic)
install(TARGETS report RUNTIME DESTINATION bin)
CMAKE
if cmake -S "$lesson_probe" -B "$lesson_probe/broken"; then
  printf '%s\n' '意外在配置阶段读取到了生成阶段的文件' >&2
  exit 1
fi
for lesson_order in after before; do
  lesson_define=OFF
  if [ "$lesson_order" = before ]; then lesson_define=ON; fi
  lesson_build="$lesson_probe/$lesson_order"
  cmake -S "$lesson_probe" -B "$lesson_build" -DCMAKE_CXX_COMPILER=clang++ \
    -DWRITE_DURING_CONFIGURE=ON -DDEFINE_BEFORE_CHILD="$lesson_define"
  cmake --build "$lesson_build"
  cmake --install "$lesson_build" --prefix "$lesson_build/stage"
  "$lesson_build/stage/bin/report"
  "$lesson_build/stage/bin/child_report"
done
```

从空目录配置时，`file(GENERATE)` 尚未写出头，随后 `file(READ)` 报错。`file(CONFIGURE)` 当场写出头，当前脚本就能读取。父目录先处理子目录，再加宏时，两份产物分别输出 `17 1` 和 `17 0`。把定义移到 `add_subdirectory` 之前后，子目录继承当时的定义，两个程序都输出 `17 1`。[CMake 的 file 命令](https://cmake.org/cmake/help/latest/command/file.html) · [目录编译定义](https://cmake.org/cmake/help/latest/prop_dir/COMPILE_DEFINITIONS.html)
