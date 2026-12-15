# CTest 执行的是当前构建产物

在互动教程目录将示例复制到临时区，再配置并构建。

```bash
lesson_scratch=.agents/cmake-test-binary
mkdir -p "$lesson_scratch/sources"
cp examples/cmake-test-binary/{CMakeLists.txt,main.cpp,recovery.cpp} "$lesson_scratch/sources/"
cmake -S "$lesson_scratch/sources" -B "$lesson_scratch/build" \
  -DCMAKE_CXX_COMPILER=clang++ -DCMAKE_CXX_FLAGS='-Wall -Wextra -pedantic'
cmake --build "$lesson_scratch/build"
ctest --test-dir "$lesson_scratch/build" --output-on-failure
```

初次测试通过。将副本的 `recovery.cpp` 中返回值改成 `9`，先只运行最后一条 `ctest` 命令。仍然通过，因为原二进制未更新。再执行 `cmake --build` 后重跑同一条测试，二进制中的新实现返回 9，测试进程以 1 退出。这里的普通 CTest 运行模式没有自动编译源码。

另一个启动入口的例子比较 GNU Make 普通目标与伪目标。同名文件会影响普通目标的时间戳判断。[Make 启动目标](../make-launch-target/README.md)

## 保存测试程序的标准输出

CTest 直接运行 `COMMAND`，可用一个按参数个数打印状态的程序观察传递方式。从教程目录运行。

```bash
lesson_ctest=.agents/cmake-test-binary/redirection
mkdir -p "$lesson_ctest/sources"
cat > "$lesson_ctest/sources/report.cpp" <<'CPP'
#include <iostream>
int main(int argc, char**) {
    std::cerr << "extra=" << argc - 1 << '\n';
    std::cout << "ready\n";
}
CPP
cat > "$lesson_ctest/sources/CMakeLists.txt" <<'CMAKE'
cmake_minimum_required(VERSION 3.20)
project(ReportArgv LANGUAGES CXX)
enable_testing()
add_executable(report report.cpp)
target_compile_options(report PRIVATE -Wall -Wextra -pedantic)
add_test(NAME broken COMMAND report > bad.txt)
add_test(NAME fixed
    COMMAND /bin/sh -c [=[exec "$1" > "$2"]=] sh
        $<TARGET_FILE:report> "${CMAKE_CURRENT_BINARY_DIR}/good output.txt")
CMAKE
cmake -S "$lesson_ctest/sources" -B "$lesson_ctest/build dir" -DCMAKE_CXX_COMPILER=clang++
cmake --build "$lesson_ctest/build dir"
ctest --test-dir "$lesson_ctest/build dir" --verbose
test ! -f "$lesson_ctest/build dir/bad.txt"
cat "$lesson_ctest/build dir/good output.txt"
```

`broken` 在日志中显示 `extra=2` 和 `ready`。`>` 与 `bad.txt` 是两个普通实参，因此没有创建文件。`fixed` 用显式 shell 解释 `>`，日志为 `extra=0`，文件正文是 `ready`。给 `$1` 和 `$2` 加引号可以保留路径中的空格。[CMake add_test](https://cmake.org/cmake/help/latest/command/add_test.html)

## 检查退出码、输出和空筛选

下面的探针以退出状态 `7` 拒绝输入。分别配置测试属性，对同一个进程状态执行不同的 CTest 检查。

```bash
lesson_status=.agents/cmake-test-binary/test-status
mkdir -p "$lesson_status/sources"
cat > "$lesson_status/sources/probe.cpp" <<'CPP'
#include <cstdio>
#include <cstring>
int main(int argc, char **argv) {
    bool reject = argc > 1 && std::strcmp(argv[1], "reject") == 0;
    std::puts(reject ? "invalid input" : "accepted");
    return reject ? 7 : 0;
}
CPP
cat > "$lesson_status/sources/CMakeLists.txt" <<'CMAKE'
cmake_minimum_required(VERSION 3.20)
project(TestResult LANGUAGES CXX)
enable_testing()
add_executable(probe probe.cpp)
target_compile_options(probe PRIVATE -Wall -Wextra -pedantic)
add_test(NAME default_reject COMMAND probe reject)
add_test(NAME expected_reject COMMAND probe reject)
set_tests_properties(expected_reject PROPERTIES WILL_FAIL TRUE)
add_test(NAME expected_but_accepted COMMAND probe)
set_tests_properties(expected_but_accepted PROPERTIES WILL_FAIL TRUE)
add_test(NAME regex_pass COMMAND probe reject)
set_tests_properties(regex_pass PROPERTIES PASS_REGULAR_EXPRESSION "invalid input")
add_test(NAME regex_fail COMMAND probe)
set_tests_properties(regex_fail PROPERTIES PASS_REGULAR_EXPRESSION "invalid input")
CMAKE
cmake -S "$lesson_status/sources" -B "$lesson_status/build" -DCMAKE_CXX_COMPILER=clang++
cmake --build "$lesson_status/build"

for lesson_test in expected_reject regex_pass; do
  ctest --test-dir "$lesson_status/build" -R "^${lesson_test}$" --output-on-failure
done
for lesson_test in default_reject expected_but_accepted regex_fail; do
  if ctest --test-dir "$lesson_status/build" -R "^${lesson_test}$" --output-on-failure; then
    exit 1
  fi
done
ctest --test-dir "$lesson_status/build" -R '^missing$'
if ctest --test-dir "$lesson_status/build" -R '^missing$' --no-tests=error; then exit 1; fi
```

`expected_reject` 用 `WILL_FAIL` 把普通非零退出判为通过。`regex_pass` 用输出满足的正则判断通过，退出状态不再是这个测试的通过条件。普通拒绝、预期拒绝却成功、缺少必需文本都失败。最后两条命令均未选出测试，带 `--no-tests=error` 的返回非零。[CTest 手册](https://cmake.org/cmake/help/latest/manual/ctest.1.html) · [输出匹配属性](https://cmake.org/cmake/help/latest/prop_test/PASS_REGULAR_EXPRESSION.html)

## 精确检查预期的拒绝码

`WILL_FAIL` 接受普通非零状态。若协议只允许退出码 2，执行脚本中应比较子进程的实际结果。

```cmake
add_test(NAME config_rejected
    COMMAND ${CMAKE_COMMAND}
       "-DCHECKER=$<TARGET_FILE:validate>" "-DMODE=rejected"
       -P "${CMAKE_CURRENT_SOURCE_DIR}/expect-rejection.cmake")
```

```cmake
# expect-rejection.cmake
execute_process(COMMAND "${CHECKER}" "${MODE}" RESULT_VARIABLE status)
if(NOT status STREQUAL "2")
    message(FATAL_ERROR "Expected rejection code 2, got: ${status}")
endif()
```

`execute_process` 可能给出整数退出码，也可能给出描述异常的字符串。实际验证中，普通退出 2 通过，退出 0、42 或进程中止均报失败。[CMake 的 execute_process](https://cmake.org/cmake/help/latest/command/execute_process.html)
## 从根目录发现测试，并核对实际的输出去向

先只在 `tests` 子目录开启测试。从根构建目录启动 CTest 时会发现零项，从子构建目录却能运行已登记的程序。再在项目根启用测试，并用同一生成的程序对照两种 Bash 重定向。

```bash
mkdir -p .agents/cmake-test-binary
lesson_probe=$(mktemp -d .agents/cmake-test-binary/root-and-streams.XXXXXX)
mkdir "$lesson_probe/tests"
cat > "$lesson_probe/main.cpp" <<'CPP'
#include <iostream>
int main() {
    std::cout << "report\n";
    std::cerr << "warning\n";
}
CPP
cat > "$lesson_probe/CMakeLists.txt" <<'CMAKE'
cmake_minimum_required(VERSION 3.20)
project(ReportDiscovery LANGUAGES CXX)
add_executable(report main.cpp)
target_compile_options(report PRIVATE -Wall -Wextra -Wpedantic)
if(ENABLE_AT_ROOT)
    enable_testing()
endif()
add_subdirectory(tests)
CMAKE
cat > "$lesson_probe/tests/CMakeLists.txt" <<'CMAKE'
enable_testing()
add_test(NAME report_smoke COMMAND report)
CMAKE
cmake -S "$lesson_probe" -B "$lesson_probe/build" -DCMAKE_CXX_COMPILER=clang++
cmake --build "$lesson_probe/build"
if ctest --test-dir "$lesson_probe/build" --no-tests=error; then
  printf '%s\n' '意外从根目录发现了测试' >&2
  exit 1
fi
ctest --test-dir "$lesson_probe/build/tests" --no-tests=error
cmake -S "$lesson_probe" -B "$lesson_probe/build" -DENABLE_AT_ROOT=ON
ctest --test-dir "$lesson_probe/build" --no-tests=error
(
  cd "$lesson_probe"
  ./build/report >both.log 2>&1
  ./build/report 2>&1 >stdout.log
  cat both.log stdout.log
)
```

根目录起初没有可用的测试入口，在根启用后能运行 `report_smoke`。程序的两次启动都写出两份原始消息。Bash 按从左到右的顺序应用重定向。先执行 `>both.log`，再执行 `2>&1`，两个描述符都指向该文件。先执行 `2>&1` 时，stderr 复制的是 stdout 当时的终端去向，后续改 stdout 不会改动它。因此第二次启动在终端看到 `warning`，文件只有 `report`。[启用测试](https://cmake.org/cmake/help/latest/command/enable_testing.html) · [Bash 重定向](https://www.gnu.org/software/bash/manual/html_node/Redirections.html)
## 单跑检查时，也准备和清理输入文件

测试属性 `DEPENDS` 安排已经被选中项的先后顺序。需要按需引入准备和清理时，把资源登记为 CTest fixture。对同一个检查条件比较两种设置。

```bash
mkdir -p .agents/cmake-test-binary
lesson_probe=$(mktemp -d .agents/cmake-test-binary/fixture.XXXXXX)
printf '%s\n' 42 > "$lesson_probe/input.txt"
cat > "$lesson_probe/check.cpp" <<'CPP'
#include <fstream>
#include <iostream>
int main() {
    std::ifstream file("quota.txt");
    int received;
    if (!(file >> received)) return 2;
    std::cout << received << '\n';
}
CPP
cat > "$lesson_probe/CMakeLists.txt" <<'CMAKE'
cmake_minimum_required(VERSION 3.20)
project(ReportFixture LANGUAGES CXX)
enable_testing()
add_executable(report check.cpp)
target_compile_options(report PRIVATE -Wall -Wextra -Wpedantic)
add_test(NAME stage_report COMMAND "${CMAKE_COMMAND}" -E copy
    "${CMAKE_CURRENT_SOURCE_DIR}/input.txt" "${CMAKE_CURRENT_BINARY_DIR}/quota.txt")
add_test(NAME check_report COMMAND report)
set_tests_properties(check_report PROPERTIES PASS_REGULAR_EXPRESSION "^42")
add_test(NAME discard_report COMMAND "${CMAKE_COMMAND}" -E rm -f quota.txt)
if(USE_FIXTURE)
    set_tests_properties(stage_report PROPERTIES FIXTURES_SETUP ReportData)
    set_tests_properties(check_report PROPERTIES FIXTURES_REQUIRED ReportData)
    set_tests_properties(discard_report PROPERTIES FIXTURES_CLEANUP ReportData)
else()
    set_tests_properties(check_report PROPERTIES DEPENDS stage_report)
    set_tests_properties(discard_report PROPERTIES DEPENDS check_report)
endif()
CMAKE
cmake -S "$lesson_probe" -B "$lesson_probe/build" -DCMAKE_CXX_COMPILER=clang++
cmake --build "$lesson_probe/build"
if ctest --test-dir "$lesson_probe/build" -R '^check_report$' --output-on-failure; then
  printf '%s\n' '意外发现输入文件' >&2
  exit 1
fi
cmake -S "$lesson_probe" -B "$lesson_probe/build" -DUSE_FIXTURE=ON
ctest --test-dir "$lesson_probe/build" -R '^check_report$' -V
test ! -e "$lesson_probe/build/quota.txt"
```

第一次只运行 `check_report`，因为输入文件缺失而失败。fixture 版用原筛选条件执行三项。先写入输入文件，中间检查打印 `42`，最后清理文件。[DEPENDS](https://cmake.org/cmake/help/latest/prop_test/DEPENDS.html) · [FIXTURES_REQUIRED](https://cmake.org/cmake/help/latest/prop_test/FIXTURES_REQUIRED.html)

## 用 Bash 保存 C++ 自检日志

Bash 中 ./probe 2>&1 | tee check.log 默认以最后一个命令的状态作为管道状态。自检退出 7、tee 成功时，默认管道状态是 0。开启 set -o pipefail 后，管道状态为最右侧非零退出值，全部成功时仍为 0。若只要自检的状态，在管道后立即读取 ${PIPESTATUS[0]}，以免后续命令覆盖。
