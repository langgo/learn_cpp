# 公共头使用 span 时的 CMake 编译要求

`total.hpp` 声明接受 `std::span<const int>` 的函数。库源文件和客户端都包含它，需要 C++20。项目默认按 C++17 编译，`target_compile_features(core PUBLIC cxx_std_20)` 将需求施加到库本身，也把它作为接口要求交给使用库的客户端。

在互动教程目录运行完整构建。示例需要 CMake 3.20 或更新版本，以及支持 `std::span` 的 C++20 工具链。

```bash
cmake -S examples/cmake-public-features -B .agents/cmake-features/build/public \
  -DCMAKE_CXX_COMPILER=clang++ -DCMAKE_EXPORT_COMPILE_COMMANDS=ON -DCMAKE_CXX_FLAGS='-Wall -Wextra -pedantic'
cmake --build .agents/cmake-features/build/public --verbose
.agents/cmake-features/build/public/app
```

```text
6
```

查看 `.agents/cmake-features/build/public/compile_commands.json` 中 `total.cpp` 和 `main.cpp` 的编译命令。在本次 Clang 20.1.8 环境中，两条命令均带 `-std=c++20`。

把四份源码和构建文件复制到新目录，比较 `PRIVATE` 对这一需求的影响。以下命令只修改副本。

```bash
mkdir -p .agents/cmake-features/sources/private
cp examples/cmake-public-features/{CMakeLists.txt,total.hpp,total.cpp,main.cpp} \
  .agents/cmake-features/sources/private/
sed 's/core PUBLIC cxx_std_20/core PRIVATE cxx_std_20/' \
  examples/cmake-public-features/CMakeLists.txt > .agents/cmake-features/sources/private/CMakeLists.txt
cmake -S .agents/cmake-features/sources/private -B .agents/cmake-features/build/private \
  -DCMAKE_CXX_COMPILER=clang++ -DCMAKE_EXPORT_COMPILE_COMMANDS=ON -DCMAKE_CXX_FLAGS='-Wall -Wextra -pedantic'
cmake --build .agents/cmake-features/build/private --verbose
```

最后一条命令预期失败。此时 `total.cpp` 用 C++20，可以生成静态库。主程序仍用项目默认的 C++17，编译 `main.cpp` 时因公共头中的 `std::span` 不可用而失败。

`target_link_libraries(app PRIVATE core)` 使 `app` 消费 `core` 的接口要求。这里的 `PRIVATE` 管的是 `app` 自己是否继续向外暴露对 `core` 的依赖。要传播头文件所需的编译特性，修改的是 `core` 的 `target_compile_features`。

若在副本把 `PUBLIC` 改成 `INTERFACE`，配置结果相反。客户端的编译命令被配置为 C++20，但 `core` 自身仍使用 C++17，构建先在 `total.cpp` 包含的 `total.hpp` 处失败。此时客户端尚未编译。

库自身依赖另一个静态库时，还需检查最终链接。见 [静态库的私有链接依赖](../cmake-static-link-dependency/README.md)。

## 公共头放在独立目录

在实验副本中将 `total.hpp` 移到 `include/`，保持两个源文件的包含语句不变。在库目标定义后加这一行，并分别用三个独立构建目录测试 `PUBLIC`、`PRIVATE` 和 `INTERFACE`。

```cmake
target_include_directories(core PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include")
```

| 参数 | 搜索目录进入哪些编译命令 | 实际结果 |
|---|---|---|
| `PUBLIC` | `total.cpp`、`main.cpp` | 两个文件均编译成功，程序输出 `6` |
| `PRIVATE` | `total.cpp` | 客户端编译时找不到 `total.hpp` |
| `INTERFACE` | `main.cpp` | 库编译时找不到 `total.hpp` |

## 对象文件和目标的公开使用要求

从教程目录建立一个独立工程。读取方需要和实现方使用同一个协议版本宏。

```bash
mkdir -p .agents/cmake-object-library/run
cd .agents/cmake-object-library/run
cat > wire.cpp <<'CPP'
int wire_version() { return WIRE_VERSION; }
CPP
cat > main.cpp <<'CPP'
#include <iostream>
#ifndef WIRE_VERSION
#error "reader must compile with the wire library version"
#endif

int wire_version();
int main() {
    std::cout << WIRE_VERSION << ' ' << wire_version() << '\n';
}
CPP
cat > CMakeLists.txt <<'CMAKE'
cmake_minimum_required(VERSION 3.20)
project(reader LANGUAGES CXX)
add_library(wire OBJECT wire.cpp)
target_compile_definitions(wire PUBLIC WIRE_VERSION=7)
add_executable(reader main.cpp)
target_sources(reader PRIVATE $<TARGET_OBJECTS:wire>)
CMAKE
cmake -S . -B build
cmake --build build
```

对象库成功编译，`main.cpp` 缺少版本宏，在读取方编译阶段报错。把最后一条目标源文件声明换成直接依赖对象库。

```bash
sed '$d' CMakeLists.txt > replacement.txt
printf '%s\n' 'target_link_libraries(reader PRIVATE wire)' >> replacement.txt
mv replacement.txt CMakeLists.txt
cmake --build build
./build/reader
```

构建重新生成。读取方取得公开编译定义，链接也使用对象库产物，输出 `7 7`。

## 关闭编译器的语言扩展

用 Clang 从教程目录运行。目标始终要求 C++20，只切换是否使用扩展。

```bash
mkdir -p .agents/cmake-language-mode/run
cd .agents/cmake-language-mode/run
cat > main.cpp <<'CPP'
#include <iostream>
int main() {
    int previous = 7;
    typeof(previous) latest = previous;
    std::cout << latest << '\n';
}
CPP
cat > CMakeLists.txt <<'CMAKE'
cmake_minimum_required(VERSION 3.21)
project(checkpoint LANGUAGES CXX)
option(STRICT_MODE "Use the standard language mode" OFF)
add_executable(checkpoint main.cpp)
set_target_properties(checkpoint PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES)
target_compile_options(checkpoint PRIVATE -Wall -Wextra)
if(STRICT_MODE)
    set_property(TARGET checkpoint PROPERTY CXX_EXTENSIONS OFF)
endif()
CMAKE
cmake -S . -B gnu -DCMAKE_CXX_COMPILER=clang++
cmake --build gnu --verbose
./gnu/checkpoint
cmake -S . -B strict -DCMAKE_CXX_COMPILER=clang++ -DSTRICT_MODE=ON
cmake --build strict --verbose
```

GNU 方言使用 `-std=gnu++20`，程序输出 `7`。严格模式使用 `-std=c++20`，Clang 拒绝这里的 `typeof`。只替换类型获取表达式。

```bash
sed 's/typeof/decltype/' main.cpp > replacement.cpp
mv replacement.cpp main.cpp
cmake --build strict --verbose
./strict/checkpoint
```

严格模式仍为 C++20，使用 `decltype` 后也输出 `7`。

## 为成对的编译选项保留参数边界

从教程目录运行。用 CMake 的 Unix Makefiles 生成器构建一个需要预包含两个头的目标。

```bash
lesson_forced=.agents/cmake-features/forced-headers
mkdir -p "$lesson_forced"
printf '#define QUOTA 7\n' > "$lesson_forced/quota.h"
printf '#define TIER 2\n' > "$lesson_forced/tier.h"
cat > "$lesson_forced/main.cpp" <<'CPP'
#include <iostream>
int main() { std::cout << QUOTA << ' ' << TIER << '\n'; }
CPP
cat > "$lesson_forced/CMakeLists.txt" <<'CMAKE'
cmake_minimum_required(VERSION 3.20)
project(forced_headers LANGUAGES CXX)
add_executable(quota main.cpp)
target_compile_options(quota PRIVATE -Wall -Wextra -pedantic)
if(GROUP_HEADERS)
    target_compile_options(quota PRIVATE
        "SHELL:-include '${CMAKE_CURRENT_SOURCE_DIR}/quota.h'"
        "SHELL:-include '${CMAKE_CURRENT_SOURCE_DIR}/tier.h'")
else()
    target_compile_options(quota PRIVATE
        -include "${CMAKE_CURRENT_SOURCE_DIR}/quota.h"
        -include "${CMAKE_CURRENT_SOURCE_DIR}/tier.h")
endif()
CMAKE
cmake -S "$lesson_forced" -B "$lesson_forced/broken" -G 'Unix Makefiles' \
  -DCMAKE_CXX_COMPILER=clang++ -DGROUP_HEADERS=OFF
cmake --build "$lesson_forced/broken" --verbose
```

详细编译行只剩一个 `-include`。因此 Clang 把 `tier.h` 当作另一份输入，报告 `cannot specify -o when generating multiple output files`。

```bash
lesson_forced=.agents/cmake-features/forced-headers
cmake -S "$lesson_forced" -B "$lesson_forced/grouped" -G 'Unix Makefiles' \
  -DCMAKE_CXX_COMPILER=clang++ -DGROUP_HEADERS=ON
cmake --build "$lesson_forced/grouped" --verbose
"$lesson_forced/grouped/quota"
```

```text
7 2
```

`SHELL:` 使每对参数作为一组参与去重，之后再拆成编译器接收的两个参数。详细编译行保留了两个 `-include`。[CMake 选项去重规则](https://cmake.org/cmake/help/latest/command/target_compile_options.html#option-de-duplication)

## 核对默认构建、显式构建与安装目录

下面从教程目录运行。两个目标复用同一份源码；`verify_tool` 是否随默认 `all` 构建由添加目标时的选项决定。

```bash
lesson_targets=.agents/cmake-features/target-and-install
mkdir -p "$lesson_targets/sources"
cat > "$lesson_targets/sources/checker.cpp" <<'CPP'
#include <iostream>
int main() { std::cout << "checker ready\n"; }
CPP
cat > "$lesson_targets/sources/CMakeLists.txt" <<'CMAKE'
cmake_minimum_required(VERSION 3.20)
project(CheckTools LANGUAGES CXX)
add_executable(checker checker.cpp)
add_executable(verify_tool EXCLUDE_FROM_ALL checker.cpp)
if(ABSOLUTE_DESTINATION)
    install(TARGETS checker RUNTIME DESTINATION "${CMAKE_INSTALL_PREFIX}/bin")
else()
    install(TARGETS checker RUNTIME DESTINATION bin)
endif()
CMAKE
lesson_live="$PWD/$lesson_targets/live"
lesson_stage="$PWD/$lesson_targets/stage"
cmake -S "$lesson_targets/sources" -B "$lesson_targets/absolute" \
  -DCMAKE_CXX_COMPILER=clang++ -DCMAKE_INSTALL_PREFIX="$lesson_live" -DABSOLUTE_DESTINATION=ON
cmake --build "$lesson_targets/absolute" --clean-first
test ! -f "$lesson_targets/absolute/verify_tool"
cmake --build "$lesson_targets/absolute" --target verify_tool
"$lesson_targets/absolute/verify_tool"
cmake --install "$lesson_targets/absolute" --prefix "$lesson_stage"
"$lesson_live/bin/checker"
cmake -S "$lesson_targets/sources" -B "$lesson_targets/relative" \
  -DCMAKE_CXX_COMPILER=clang++ -DCMAKE_INSTALL_PREFIX="$lesson_live" -DABSOLUTE_DESTINATION=OFF
cmake --build "$lesson_targets/relative"
cmake --install "$lesson_targets/relative" --prefix "$lesson_stage"
"$lesson_stage/bin/checker"
```

默认构建跳过 `verify_tool`，指定名称后可调用它。绝对安装目的地在生成规则时已指向 `live/bin`。相对目的地 `bin` 由本次安装的实际前缀定位到 `stage/bin`。三个启动命令都输出 `checker ready`。[CMake 目标属性](https://cmake.org/cmake/help/latest/prop_tgt/EXCLUDE_FROM_ALL.html) · [CMake 安装命令](https://cmake.org/cmake/help/latest/command/install.html)

## 按配置选择实际链接的静态库

从本目录所在的教程根目录运行。示例中的 `Audit` 是单配置生成器选择的自定义配置。没有将它列为调试配置时，`optimized` 选择 `fast`。

```bash
lesson_link_config=.agents/cmake-features/link-config
mkdir -p "$lesson_link_config/source"
printf 'const char* mode() { return "checked"; }\n' > "$lesson_link_config/source/checked.cpp"
printf 'const char* mode() { return "fast"; }\n' > "$lesson_link_config/source/fast.cpp"
cat > "$lesson_link_config/source/main.cpp" <<'CPP'
#include <iostream>
const char* mode();
int main() { std::cout << mode() << '\n'; }
CPP
cat > "$lesson_link_config/source/CMakeLists.txt" <<'CMAKE'
cmake_minimum_required(VERSION 3.20)
project(LinkConfig LANGUAGES CXX)
add_library(checked STATIC checked.cpp)
add_library(fast STATIC fast.cpp)
add_executable(report main.cpp)
if(AUDIT_IS_DEBUG)
    set_property(GLOBAL PROPERTY DEBUG_CONFIGURATIONS Debug Audit)
endif()
target_link_libraries(report PRIVATE debug checked optimized fast)
CMAKE

for lesson_case in Debug:OFF Audit:OFF Audit:ON; do
  lesson_config=${lesson_case%:*}
  lesson_classify=${lesson_case#*:}
  lesson_build="$lesson_link_config/$lesson_config-$lesson_classify"
  cmake -S "$lesson_link_config/source" -B "$lesson_build" -G 'Unix Makefiles' \
    -DCMAKE_CXX_COMPILER=clang++ -DCMAKE_BUILD_TYPE="$lesson_config" \
    -DAUDIT_IS_DEBUG="$lesson_classify"
  cmake --build "$lesson_build" --verbose
  "$lesson_build/report"
done
```

三个程序依次输出 `checked`、`fast`、`checked`。配置属性设在首个 `target_link_libraries` 之前，以便生成正确的依赖。[CMake 的 DEBUG_CONFIGURATIONS](https://cmake.org/cmake/help/latest/prop_gbl/DEBUG_CONFIGURATIONS.html)

## 核对安装包对外导出的目标名

在教程目录运行。库内部的别名和安装后提供的名字由两处规则确定。

```bash
lesson_package=.agents/cmake-features/package-name
mkdir -p "$lesson_package"/{producer,consumer}
printf 'int render() { return 42; }\n' > "$lesson_package/producer/render.cpp"
cat > "$lesson_package/producer/FormatConfig.cmake" <<'CMAKE'
include("${CMAKE_CURRENT_LIST_DIR}/FormatTargets.cmake")
CMAKE
cat > "$lesson_package/producer/CMakeLists.txt" <<'CMAKE'
cmake_minimum_required(VERSION 3.20)
project(Format LANGUAGES CXX)
add_library(render_impl STATIC render.cpp)
add_library(Format::renderer ALIAS render_impl)
if(PUBLIC_EXPORT_NAME)
    set_target_properties(render_impl PROPERTIES EXPORT_NAME renderer)
endif()
install(TARGETS render_impl EXPORT FormatTargets ARCHIVE DESTINATION lib)
install(EXPORT FormatTargets NAMESPACE Format:: DESTINATION lib/cmake/Format)
install(FILES FormatConfig.cmake DESTINATION lib/cmake/Format)
CMAKE
cat > "$lesson_package/consumer/CMakeLists.txt" <<'CMAKE'
cmake_minimum_required(VERSION 3.20)
project(Consumer LANGUAGES CXX)
find_package(Format CONFIG REQUIRED)
add_executable(report main.cpp)
target_link_libraries(report PRIVATE Format::renderer)
CMAKE
cat > "$lesson_package/consumer/main.cpp" <<'CPP'
#include <iostream>
int render();
int main() { std::cout << render() << '\n'; }
CPP
for lesson_use_name in OFF ON; do
  lesson_case="$lesson_package/$lesson_use_name"
  cmake -S "$lesson_package/producer" -B "$lesson_case/build" \
    -DCMAKE_CXX_COMPILER=clang++ -DPUBLIC_EXPORT_NAME="$lesson_use_name"
  cmake --build "$lesson_case/build"
  cmake --install "$lesson_case/build" --prefix "$PWD/$lesson_case/install"
  if cmake -S "$lesson_package/consumer" -B "$lesson_case/example" \
      -DCMAKE_CXX_COMPILER=clang++ -DCMAKE_PREFIX_PATH="$PWD/$lesson_case/install"; then
    test "$lesson_use_name" = ON
    cmake --build "$lesson_case/example"
    "$lesson_case/example/report"
  else
    test "$lesson_use_name" = OFF
  fi
done
```

原安装包导出 `Format::render_impl`，因此消费方在生成阶段无法解析 `Format::renderer`。给底层目标设置 `EXPORT_NAME` 后，消费方构建成功，输出 `42`。[CMake 的 EXPORT_NAME](https://cmake.org/cmake/help/latest/prop_tgt/EXPORT_NAME.html)

## 接口源码采用消费目标的编译定义

下面两个目标都定义 `POLICY_LIMIT`。通过 `compile_commands.json` 确认 `report.cpp` 由谁编译。

```bash
lesson_iface=.agents/cmake-features/interface-source
mkdir -p "$lesson_iface/sources"
printf 'int policy_anchor() { return 0; }\n' > "$lesson_iface/sources/anchor.cpp"
printf 'int report() { return POLICY_LIMIT; }\n' > "$lesson_iface/sources/report.cpp"
cat > "$lesson_iface/sources/main.cpp" <<'CPP'
#include <iostream>
int report();
int main() { std::cout << report() << '\n'; }
CPP
cat > "$lesson_iface/sources/CMakeLists.txt" <<'CMAKE'
cmake_minimum_required(VERSION 3.20)
project(LimitCheck LANGUAGES CXX)
add_library(policy STATIC anchor.cpp)
target_compile_definitions(policy PRIVATE POLICY_LIMIT=4)
if(USE_INTERFACE)
    target_sources(policy INTERFACE report.cpp)
else()
    target_sources(policy PRIVATE report.cpp)
endif()
add_executable(check_policy main.cpp)
target_compile_definitions(check_policy PRIVATE POLICY_LIMIT=9)
target_link_libraries(check_policy PRIVATE policy)
CMAKE
for lesson_mode in OFF ON; do
  lesson_build="$lesson_iface/$lesson_mode"
  cmake -S "$lesson_iface/sources" -B "$lesson_build" -G 'Unix Makefiles' \
    -DCMAKE_CXX_COMPILER=clang++ -DCMAKE_EXPORT_COMPILE_COMMANDS=ON \
    -DUSE_INTERFACE="$lesson_mode"
  cmake --build "$lesson_build"
  "$lesson_build/check_policy"
  rg 'command.*report\.cpp' "$lesson_build/compile_commands.json"
done
```

先输出 `4`，并在编译命令中看到 `policy.dir` 和 `-DPOLICY_LIMIT=4`。改成 `INTERFACE` 后输出 `9`，编译命令改用 `check_policy.dir` 和它自己的定义。[CMake 的 target_sources](https://cmake.org/cmake/help/latest/command/target_sources.html)

## 已安装的目标怎样让消费者找到头文件

先复制头文件，再分别验证仅提供构建树路径、同时提供安装树路径的结果。下面使用 macOS 的归档工具，以匹配后续用 Apple 链接器链接的消费方。

```bash
mkdir -p .agents/cmake-features
lesson_headers=$(mktemp -d .agents/cmake-features/install-headers.XXXXXX)
mkdir -p "$lesson_headers"/{producer/include,consumer}
printf 'int quota();\n' > "$lesson_headers/producer/include/quota.hpp"
printf '#include "quota.hpp"\nint quota() { return 7; }\n' > "$lesson_headers/producer/quota.cpp"
cat > "$lesson_headers/producer/CMakeLists.txt" <<'CMAKE'
cmake_minimum_required(VERSION 3.20)
project(Quota LANGUAGES CXX)
add_library(quota STATIC quota.cpp)
target_include_directories(quota PUBLIC
    "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>")
if(WITH_INSTALLED_HEADERS)
    target_include_directories(quota PUBLIC "$<INSTALL_INTERFACE:include>")
endif()
install(TARGETS quota EXPORT QuotaTargets ARCHIVE DESTINATION lib)
install(EXPORT QuotaTargets DESTINATION lib/cmake/Quota)
install(FILES include/quota.hpp DESTINATION include)
CMAKE
cat > "$lesson_headers/consumer/main.cpp" <<'CPP'
#include "quota.hpp"
#include <iostream>
int main() { std::cout << quota() << '\n'; }
CPP
cat > "$lesson_headers/consumer/CMakeLists.txt" <<'CMAKE'
cmake_minimum_required(VERSION 3.20)
project(Consumer LANGUAGES CXX)
include("${STAGE}/lib/cmake/Quota/QuotaTargets.cmake")
add_executable(check main.cpp)
target_link_libraries(check PRIVATE quota)
CMAKE
for lesson_mode in OFF ON; do
  lesson_case="$lesson_headers/$lesson_mode"
  lesson_prefix="$PWD/$lesson_case/install"
  cmake -S "$lesson_headers/producer" -B "$lesson_case/producer" \
    -DCMAKE_CXX_COMPILER=clang++ -DCMAKE_AR=/usr/bin/ar -DCMAKE_RANLIB=/usr/bin/ranlib \
    -DWITH_INSTALLED_HEADERS="$lesson_mode"
  cmake --build "$lesson_case/producer"
  cmake --install "$lesson_case/producer" --prefix "$lesson_prefix"
  test -f "$lesson_prefix/include/quota.hpp"
  if test "$lesson_mode" = ON; then
    mv "$lesson_prefix" "$lesson_prefix-relocated"
    lesson_prefix="$lesson_prefix-relocated"
  fi
  cmake -S "$lesson_headers/consumer" -B "$lesson_case/consumer" \
    -DCMAKE_CXX_COMPILER=clang++ -DSTAGE="$lesson_prefix"
  if cmake --build "$lesson_case/consumer" --verbose; then
    test "$lesson_mode" = ON
    "$lesson_case/consumer/check"
  else
    test "$lesson_mode" = OFF
  fi
done
```

两份安装树都含 `include/quota.hpp`。第一份的导入目标缺少头文件搜索路径，消费方编译报告找不到 `quota.hpp`。第二份带相对的 `INSTALL_INTERFACE`，移动整个安装前缀后仍通过编译、链接，输出 `7`。[CMake 的安装树使用要求](https://cmake.org/cmake/help/latest/command/target_include_directories.html)

## 依赖可触发子目录构建，父目录安装仍单独判断

下面的 `suite` 是父级默认目标，显式依赖子目录的 `quota`。

```bash
lesson_subdir=.agents/cmake-features/subdir-install
mkdir -p "$lesson_subdir/source/tool"
cat > "$lesson_subdir/source/tool/main.cpp" <<'CPP'
#include <cstdio>
int main() { std::puts("quota=7"); }
CPP
cat > "$lesson_subdir/source/tool/CMakeLists.txt" <<'CMAKE'
add_executable(quota main.cpp)
install(TARGETS quota RUNTIME DESTINATION bin)
CMAKE
cat > "$lesson_subdir/source/CMakeLists.txt" <<'CMAKE'
cmake_minimum_required(VERSION 3.20)
project(Quota LANGUAGES CXX)
if(EXCLUDE_TOOL)
    add_subdirectory(tool EXCLUDE_FROM_ALL)
else()
    add_subdirectory(tool)
endif()
add_custom_target(suite ALL)
add_dependencies(suite quota)
CMAKE
for lesson_mode in ON OFF; do
  lesson_build="$lesson_subdir/build-$lesson_mode"
  lesson_install="$lesson_subdir/stage-$lesson_mode"
  rm -f "$lesson_install/bin/quota"
  cmake -S "$lesson_subdir/source" -B "$lesson_build" \
    -DCMAKE_CXX_COMPILER=clang++ -DEXCLUDE_TOOL="$lesson_mode"
  cmake --build "$lesson_build"
  "$lesson_build/tool/quota"
  cmake --install "$lesson_build" --prefix "$PWD/$lesson_install"
  if test "$lesson_mode" = ON; then
    test ! -f "$lesson_install/bin/quota"
  else
    "$lesson_install/bin/quota"
  fi
done
```

两次构建都能启动 `tool/quota` 并输出 `quota=7`。保留目录级排除时，父级安装不会执行子目录的安装命令。移除排除后，安装产物也能独立启动。[CMake 目录的 EXCLUDE_FROM_ALL](https://cmake.org/cmake/help/latest/prop_dir/EXCLUDE_FROM_ALL.html)

## 安装包配置先查找公开依赖

示例库的链接接口保留 `Threads::Threads` 引用。让干净消费者分别读取两份配置。此处使用 macOS 的归档工具。

```bash
lesson_deps=.agents/cmake-features/package-dependency
mkdir -p "$lesson_deps"/{producer,consumer}
printf 'int pulse() { return 7; }\n' > "$lesson_deps/producer/pulse.cpp"
cat > "$lesson_deps/producer/CMakeLists.txt" <<'CMAKE'
cmake_minimum_required(VERSION 3.20)
project(Pulse LANGUAGES CXX)
find_package(Threads REQUIRED)
add_library(pulse STATIC pulse.cpp)
target_link_libraries(pulse PUBLIC Threads::Threads)
if(WITH_DEPENDENCY)
    set(dependency_code "include(CMakeFindDependencyMacro)\nfind_dependency(Threads)")
endif()
configure_file(PulseConfig.cmake.in PulseConfig.cmake @ONLY)
install(TARGETS pulse EXPORT PulseTargets ARCHIVE DESTINATION lib)
install(EXPORT PulseTargets NAMESPACE Pulse:: DESTINATION lib/cmake/Pulse)
install(FILES "${CMAKE_CURRENT_BINARY_DIR}/PulseConfig.cmake" DESTINATION lib/cmake/Pulse)
CMAKE
cat > "$lesson_deps/producer/PulseConfig.cmake.in" <<'CMAKE'
@dependency_code@
include("${CMAKE_CURRENT_LIST_DIR}/PulseTargets.cmake")
CMAKE
cat > "$lesson_deps/consumer/CMakeLists.txt" <<'CMAKE'
cmake_minimum_required(VERSION 3.20)
project(PulseClient LANGUAGES CXX)
find_package(Pulse CONFIG REQUIRED)
add_executable(client main.cpp)
target_link_libraries(client PRIVATE Pulse::pulse)
CMAKE
cat > "$lesson_deps/consumer/main.cpp" <<'CPP'
#include <iostream>
int pulse();
int main() { std::cout << pulse() << '\n'; }
CPP
for lesson_mode in OFF ON; do
  lesson_case="$lesson_deps/$lesson_mode"
  cmake -S "$lesson_deps/producer" -B "$lesson_case/build" \
    -DCMAKE_CXX_COMPILER=clang++ -DCMAKE_AR=/usr/bin/ar -DCMAKE_RANLIB=/usr/bin/ranlib \
    -DWITH_DEPENDENCY="$lesson_mode"
  cmake --build "$lesson_case/build"
  cmake --install "$lesson_case/build" --prefix "$PWD/$lesson_case/install"
  if cmake -S "$lesson_deps/consumer" -B "$lesson_case/client" \
      -DCMAKE_CXX_COMPILER=clang++ -DCMAKE_PREFIX_PATH="$PWD/$lesson_case/install"; then
    test "$lesson_mode" = ON
    cmake --build "$lesson_case/client"
    "$lesson_case/client/client"
  else
    test "$lesson_mode" = OFF
  fi
done
```

第一份配置导入的目标引用了尚未建立的 `Threads::Threads`，生成阶段报告找不到目标。第二份配置先执行 `find_dependency(Threads)`，之后才载入导出目标，消费者实际构建、链接并输出 `7`。[CMakeFindDependencyMacro](https://cmake.org/cmake/help/latest/module/CMakeFindDependencyMacro.html)

## 安装前核对本轮构建产物

安装命令只读取现有构建目录。先构建一个旧产物，改源码后直接安装，再重新构建并安装到另一前缀。

```bash
mkdir -p .agents/cmake-features
lesson_install=$(mktemp -d .agents/cmake-features/install-current.XXXXXX)
cat > "$lesson_install/CMakeLists.txt" <<'CMAKE'
cmake_minimum_required(VERSION 3.20)
project(QuotaCli LANGUAGES CXX)
add_executable(quota main.cpp)
install(TARGETS quota RUNTIME DESTINATION bin)
CMAKE
printf '#include <cstdio>\nint main() { std::puts("4"); }\n' > "$lesson_install/main.cpp"
cmake -S "$lesson_install" -B "$lesson_install/build" -DCMAKE_CXX_COMPILER=clang++
if cmake --install "$lesson_install/build" --prefix "$PWD/$lesson_install/empty"; then exit 1; fi
cmake --build "$lesson_install/build"
printf '#include <cstdio>\nint main() { std::puts("9"); }\n' > "$lesson_install/main.cpp"
cmake --install "$lesson_install/build" --prefix "$PWD/$lesson_install/old"
"$lesson_install/old/bin/quota"
cmake --build "$lesson_install/build" --clean-first
cmake --install "$lesson_install/build" --prefix "$PWD/$lesson_install/new"
"$lesson_install/new/bin/quota"
```

空构建目录在安装时找不到程序。源码已经改变但尚未重建时仍安装旧二进制，输出 `4`；构建并安装后输出 `9`。[CMake 的安装命令](https://cmake.org/cmake/help/latest/manual/cmake.1.html#install-a-project)
## 只让库的警告成为错误

`target_compile_options(quota PUBLIC -Werror)` 会让依赖库的可执行程序也以错误处理警告。下面的报表目标用 `PRIVATE` 链接，仍会消费库的公开要求。从教程目录分别配置并构建两个版本。

```bash
mkdir -p .agents/cmake-public-features
lesson_probe=$(mktemp -d .agents/cmake-public-features/warning-scope.XXXXXX)
cat > "$lesson_probe/CMakeLists.txt" <<'CMAKE'
cmake_minimum_required(VERSION 3.20)
project(QuotaWarnings LANGUAGES CXX)
add_library(quota STATIC quota.cpp)
target_compile_options(quota ${WARNING_SCOPE} -Wall -Wextra -Wpedantic -Werror)
add_executable(report main.cpp)
target_link_libraries(report PRIVATE quota)
CMAKE
printf '%s\n' 'int quota() { return 7; }' > "$lesson_probe/quota.cpp"
cat > "$lesson_probe/main.cpp" <<'CPP'
#include <iostream>
int quota();
[[deprecated("use new reader")]] int legacy_reader() { return quota(); }
int main() { std::cout << legacy_reader() << '\n'; }
CPP
cmake -S "$lesson_probe" -B "$lesson_probe/public" \
  -DCMAKE_CXX_COMPILER=clang++ -DWARNING_SCOPE=PUBLIC
if cmake --build "$lesson_probe/public" --verbose; then
  printf '%s\n' '意外构建成功' >&2
  exit 1
fi
cmake -S "$lesson_probe" -B "$lesson_probe/private" \
  -DCMAKE_CXX_COMPILER=clang++ -DWARNING_SCOPE=PRIVATE
cmake --build "$lesson_probe/private" --verbose
"$lesson_probe/private/report"
```

`PUBLIC` 版的两份编译命令均含 `-Werror`，报表编译因弃用诊断失败。`PRIVATE` 版只有库的编译命令含 `-Werror`。报表保留弃用告警，成功链接并输出 `7`。[目标编译选项](https://cmake.org/cmake/help/latest/command/target_compile_options.html)

## 安装资源目录时保留哪一层

源目录末尾的斜杠决定是否保留该目录名。从教程目录运行，用同一个程序读取两个版本实际安装的文件。

```bash
mkdir -p .agents/cmake-public-features
lesson_probe=$(mktemp -d .agents/cmake-public-features/resource-layout.XXXXXX)
mkdir "$lesson_probe/assets"
printf '%s\n' 27 > "$lesson_probe/assets/quota.txt"
cat > "$lesson_probe/CMakeLists.txt" <<'CMAKE'
cmake_minimum_required(VERSION 3.20)
project(QuotaInstall LANGUAGES CXX)
add_executable(read_quota main.cpp)
install(TARGETS read_quota RUNTIME DESTINATION bin)
install(DIRECTORY ${ASSET_DIR} DESTINATION share)
CMAKE
cat > "$lesson_probe/main.cpp" <<'CPP'
#include <fstream>
#include <iostream>
int main(int argc, char** argv) {
    if (argc != 2) return 1;
    std::ifstream file(argv[1]);
    int quota;
    if (!(file >> quota)) return 1;
    std::cout << quota << '\n';
}
CPP
for lesson_form in contents directory; do
  lesson_assets=assets
  if [ "$lesson_form" = contents ]; then lesson_assets=assets/; fi
  lesson_build="$lesson_probe/$lesson_form"
  cmake -S "$lesson_probe" -B "$lesson_build" \
    -DCMAKE_CXX_COMPILER=clang++ -DASSET_DIR="$lesson_assets"
  cmake --build "$lesson_build"
  cmake --install "$lesson_build" --prefix "$(cd "$lesson_build" && pwd)/stage"
done
"$lesson_probe/contents/stage/bin/read_quota" "$lesson_probe/contents/stage/share/quota.txt"
if "$lesson_probe/directory/stage/bin/read_quota" "$lesson_probe/directory/stage/share/quota.txt"; then
  printf '%s\n' '意外找到旧位置的资源' >&2
  exit 1
fi
"$lesson_probe/directory/stage/bin/read_quota" "$lesson_probe/directory/stage/share/assets/quota.txt"
```

`assets/` 版在 `share/quota.txt` 读取 `27`。`assets` 版保留目录名，读取前一位置失败并退出 1，换成 `share/assets/quota.txt` 后输出 `27`。[目录安装规则](https://cmake.org/cmake/help/latest/command/install.html#directory)

## 组件安装也要交付运行所需的配置

可执行文件可以随 Runtime 安装，配置规则却可能仍属于默认组件 Unspecified。用空的安装目录检查每种安装方式，再启动实际产物。从教程目录运行。

```bash
mkdir -p .agents/cmake-public-features
lesson_probe=$(mktemp -d .agents/cmake-public-features/runtime-component.XXXXXX)
lesson_probe=$(cd "$lesson_probe" && pwd)
printf '%s\n' 7 > "$lesson_probe/quota.txt"
cat > "$lesson_probe/main.cpp" <<'CPP'
#include <fstream>
#include <iostream>
int main() {
    std::ifstream file("share/quota/quota.txt");
    int quota;
    if (!(file >> quota)) {
        std::cerr << "invalid quota\n";
        return 2;
    }
    std::cout << quota << '\n';
}
CPP
cat > "$lesson_probe/CMakeLists.txt" <<'CMAKE'
cmake_minimum_required(VERSION 3.20)
project(QuotaComponent LANGUAGES CXX)
add_executable(quota main.cpp)
target_compile_options(quota PRIVATE -Wall -Wextra -Wpedantic)
install(TARGETS quota RUNTIME DESTINATION bin COMPONENT Runtime)
if(PACK_CONFIG)
    install(FILES quota.txt DESTINATION share/quota COMPONENT Runtime)
else()
    install(FILES quota.txt DESTINATION share/quota)
endif()
CMAKE
cmake -S "$lesson_probe" -B "$lesson_probe/build" -DCMAKE_CXX_COMPILER=clang++
cmake --build "$lesson_probe/build"
cmake --install "$lesson_probe/build" --prefix "$lesson_probe/full"
(cd "$lesson_probe/full" && ./bin/quota)
cmake --install "$lesson_probe/build" --prefix "$lesson_probe/runtime" --component Runtime
if (cd "$lesson_probe/runtime" && ./bin/quota); then
  printf '%s\n' '意外完成了启动检查' >&2
  exit 1
else
  test "$?" -eq 2
fi
cmake -S "$lesson_probe" -B "$lesson_probe/build" -DPACK_CONFIG=ON
cmake --install "$lesson_probe/build" --prefix "$lesson_probe/fixed" --component Runtime
(cd "$lesson_probe/fixed" && ./bin/quota)
```

完整安装和修复后的 Runtime 安装均输出 `7`。初版 Runtime 仍安装了 `bin/quota`，但配置未进入安装树，启动时显示 `invalid quota` 并退出 2。组件需要包含启动所用的每项文件。[CMake 安装组件](https://cmake.org/cmake/help/latest/command/install.html)

## 按目标名构建，按产物名启动

`OUTPUT_NAME` 修改磁盘上的文件基名。下面仍构建逻辑目标 `quota`，从安装目录启动 `quota-cli`。程序还依赖找到的 SDK 静态库。用同一个构建目录切换 SDK，观察缓存保留的库路径。

```bash
mkdir -p .agents/cmake-public-features
lesson_probe=$(mktemp -d .agents/cmake-public-features/sdk-switch.XXXXXX)
lesson_probe=$(cd "$lesson_probe" && pwd)
for lesson_value in 7 9; do
  lesson_sdk="$lesson_probe/sdk$lesson_value"
  mkdir "$lesson_sdk"
  printf 'int quota_value() { return %s; }\n' "$lesson_value" > "$lesson_sdk/quota.cpp"
  clang++ -Wall -Wextra -Wpedantic -c "$lesson_sdk/quota.cpp" -o "$lesson_sdk/quota.o"
  ar rcs "$lesson_sdk/libquota_sdk.a" "$lesson_sdk/quota.o"
done
cat > "$lesson_probe/main.cpp" <<'CPP'
#include <iostream>
int quota_value();
int main() { std::cout << quota_value() << '\n'; }
CPP
cat > "$lesson_probe/CMakeLists.txt" <<'CMAKE'
cmake_minimum_required(VERSION 3.20)
project(QuotaSwitch LANGUAGES CXX)
find_library(QUOTA_LIBRARY NAMES quota_sdk PATHS "${SDK_ROOT}" NO_DEFAULT_PATH REQUIRED)
add_executable(quota main.cpp)
target_compile_options(quota PRIVATE -Wall -Wextra -Wpedantic)
target_link_libraries(quota PRIVATE "${QUOTA_LIBRARY}")
set_target_properties(quota PROPERTIES OUTPUT_NAME quota-cli)
install(TARGETS quota RUNTIME DESTINATION bin)
CMAKE
cmake -S "$lesson_probe" -B "$lesson_probe/build" \
  -DCMAKE_CXX_COMPILER=clang++ -DSDK_ROOT="$lesson_probe/sdk7"
if cmake --build "$lesson_probe/build" --target quota-cli; then
  printf '%s\n' '意外找到了同名构建目标' >&2
  exit 1
fi
cmake --build "$lesson_probe/build" --target quota
cmake --install "$lesson_probe/build" --prefix "$lesson_probe/stage"
"$lesson_probe/stage/bin/quota-cli"

cmake -S "$lesson_probe" -B "$lesson_probe/build" -DSDK_ROOT="$lesson_probe/sdk9"
cmake --build "$lesson_probe/build" --target quota
"$lesson_probe/build/quota-cli"

cmake -S "$lesson_probe" -B "$lesson_probe/build" -UQUOTA_LIBRARY -DSDK_ROOT="$lesson_probe/sdk9"
cmake --build "$lesson_probe/build" --target quota
"$lesson_probe/build/quota-cli"
```

以文件名作为目标时，干净构建目录没有该目标。用目标名构建并安装后，程序输出 `7`。第二次配置只改 SDK 根目录，`find_library` 复用已有的 `QUOTA_LIBRARY`，仍输出 `7`。用 `-UQUOTA_LIBRARY` 清除查找结果后，重新配置并链接，程序输出 `9`。[产物名称](https://cmake.org/cmake/help/latest/prop_tgt/OUTPUT_NAME.html) · [库搜索和缓存](https://cmake.org/cmake/help/latest/command/find_library.html)
## 导出目标时，一并安装公共头文件集合

CMake 3.23 起可以用 `FILE_SET HEADERS` 声明公共头文件集合。导出目标时，同时告诉安装规则这组文件的去向。下面用两个配置验证缺失规则和实际消费安装包的结果。

```bash
mkdir -p .agents/cmake-public-features
lesson_probe=$(mktemp -d .agents/cmake-public-features/header-set.XXXXXX)
lesson_probe=$(cd "$lesson_probe" && pwd)
mkdir -p "$lesson_probe/provider/include/quota" "$lesson_probe/consumer"
printf '%s\n' '#pragma once' 'inline int quota_value() { return 7; }' \
  > "$lesson_probe/provider/include/quota/config.hpp"
cat > "$lesson_probe/provider/CMakeLists.txt" <<'CMAKE'
cmake_minimum_required(VERSION 3.23)
project(QuotaProvider LANGUAGES CXX)
add_library(quota INTERFACE)
target_sources(quota INTERFACE
    FILE_SET HEADERS BASE_DIRS include FILES include/quota/config.hpp)
if(INSTALL_HEADERS)
    install(TARGETS quota EXPORT QuotaTargets FILE_SET HEADERS DESTINATION include)
else()
    install(TARGETS quota EXPORT QuotaTargets)
endif()
install(EXPORT QuotaTargets NAMESPACE Quota:: DESTINATION lib/cmake/Quota)
CMAKE
if cmake -S "$lesson_probe/provider" -B "$lesson_probe/broken"; then
  printf '%s\n' '意外导出了缺少头文件安装规则的目标' >&2
  exit 1
fi
cmake -S "$lesson_probe/provider" -B "$lesson_probe/provider-build" -DINSTALL_HEADERS=ON
cmake --install "$lesson_probe/provider-build" --prefix "$lesson_probe/stage"
cat > "$lesson_probe/consumer/main.cpp" <<'CPP'
#include <iostream>
#include <quota/config.hpp>
int main() { std::cout << quota_value() << '\n'; }
CPP
cat > "$lesson_probe/consumer/CMakeLists.txt" <<'CMAKE'
cmake_minimum_required(VERSION 3.23)
project(QuotaConsumer LANGUAGES CXX)
include("${QUOTA_PREFIX}/lib/cmake/Quota/QuotaTargets.cmake")
add_executable(report main.cpp)
target_compile_options(report PRIVATE -Wall -Wextra -Wpedantic)
target_link_libraries(report PRIVATE Quota::quota)
CMAKE
cmake -S "$lesson_probe/consumer" -B "$lesson_probe/consumer-build" \
  -DCMAKE_CXX_COMPILER=clang++ -DQUOTA_PREFIX="$lesson_probe/stage"
cmake --build "$lesson_probe/consumer-build"
"$lesson_probe/consumer-build/report"
```

初版配置报告没有安装所有接口文件集合。补上 `FILE_SET HEADERS DESTINATION include` 后，安装树含 `include/quota/config.hpp`。消费方通过导入的 `Quota::quota` 获得安装头的搜索路径，构建并执行时输出 `7`。[声明文件集合](https://cmake.org/cmake/help/latest/command/target_sources.html#file-sets) · [安装目标](https://cmake.org/cmake/help/latest/command/install.html#targets)
## 系统头路径的顺序与普通搜索路径

两个目录都有同名的 `quota.hpp`。给备用目录加 `BEFORE`，再分别作为系统目录和普通目录传给编译器，核对实际包含的文件。

```bash
mkdir -p .agents/cmake-public-features
lesson_probe=$(mktemp -d .agents/cmake-public-features/include-order.XXXXXX)
mkdir "$lesson_probe/normal" "$lesson_probe/vendor"
printf '%s\n' '#define QUOTA 7' > "$lesson_probe/normal/quota.hpp"
printf '%s\n' '#define QUOTA 9' > "$lesson_probe/vendor/quota.hpp"
cat > "$lesson_probe/main.cpp" <<'CPP'
#include <iostream>
#include <quota.hpp>
int main() { std::cout << QUOTA << '\n'; }
CPP
cat > "$lesson_probe/CMakeLists.txt" <<'CMAKE'
cmake_minimum_required(VERSION 3.20)
project(QuotaIncludes LANGUAGES CXX)
add_executable(report main.cpp)
target_compile_options(report PRIVATE -Wall -Wextra -Wpedantic)
target_include_directories(report PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/normal")
if(USE_SYSTEM)
    target_include_directories(report SYSTEM BEFORE PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/vendor")
else()
    target_include_directories(report BEFORE PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/vendor")
endif()
CMAKE
for lesson_case in ON OFF; do
  lesson_build="$lesson_probe/build-$lesson_case"
  cmake -S "$lesson_probe" -B "$lesson_build" \
    -DCMAKE_CXX_COMPILER=clang++ -DUSE_SYSTEM="$lesson_case"
  cmake --build "$lesson_build" --verbose
  "$lesson_build/report"
done
```

`SYSTEM BEFORE` 版的系统路径仍在普通路径之后搜索，程序输出 `7`。去掉 `SYSTEM` 后，两项都属于普通路径，`BEFORE` 让备用头先匹配，输出 `9`。查看实际编译命令区分 `-I` 和 `-isystem`。[CMake 头文件路径](https://cmake.org/cmake/help/latest/command/target_include_directories.html)
