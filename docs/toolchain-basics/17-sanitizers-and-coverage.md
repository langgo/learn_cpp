# 17 Sanitizer 与覆盖率：检查实际执行路径

Sanitizer 在编译时插入检查，运行时报告特定错误。
覆盖率工具记录代码是否执行。二者都依赖实际运行的路径。

这类工具不要求单独的配置文件；最小入口是完整的编译参数、运行命令和数据输出路径。
以下从仓库根目录先进入 `examples/toolchain-basics`，使用已有 `include/` 和 `src/`。

## 1. 用 ASan 与 UBSan 编译

在[公共练习目录](../../examples/toolchain-basics/README.md)运行：

```bash
mkdir -p build/sanitized
clang++ -std=c++23 -Wall -Wextra -Wpedantic -g -O1 \
  -fno-omit-frame-pointer -fsanitize=address,undefined \
  -Iinclude src/math.cpp src/test_math.cpp -o build/sanitized/hello_test
./build/sanitized/hello_test
```

本机执行该测试退出状态为 `0`，无诊断输出。
它只覆盖测试执行的两个合法输入，不证明 `add_one()` 对所有 `int` 输入都安全。
例如有符号整数溢出仍需在函数契约或实现中处理。

| 工具 | 主要检查 |
|---|---|
| ASan，`address` | 越界、释放后使用等内存错误 |
| UBSan，`undefined` | 部分未定义行为，例如部分非法运算 |
| TSan，`thread` | 数据竞争，需受支持的平台与线程程序 |

TSan 需单独构建，不能与 ASan 合并。本轮已运行下文具有明确同步关系的线程示例。
Sanitizer 不覆盖所有未定义行为，其支持与诊断取决于平台和运行库。

### TSan 的独立入口

项目提供 [thread_sanitizer.cpp](../../examples/toolchain-basics/thread_sanitizer.cpp)，最低需要 C++11。
它在工作线程中写入数值，主线程在 `join()` 返回后读取，具有明确的同步关系：

```cpp
#include <iostream>
#include <thread>

int main()
{
    int answer = 0;
    std::thread worker([&answer] { answer = 42; });
    // join 返回后再读取工作线程写入的值。
    worker.join();
    std::cout << "answer = " << answer << '\n';
}
```

在提供 TSan 运行库且支持目标平台的 Clang/GCC 环境中：

```bash
mkdir -p build/tsan
clang++ -std=c++23 -Wall -Wextra -Wpedantic -g -O1 \
  -fsanitize=thread -pthread thread_sanitizer.cpp -o build/tsan/hello
./build/tsan/hello
```

程序正常输出 `answer = 42`；这里演示单独的编译、链接和运行入口。
本机 AppleClang 21 的 TSan 构建和运行通过，未产生竞争诊断；这不等于验证了错误程序的检测覆盖率。
去掉 `join()` 后读取共享变量可能产生数据竞争，本篇不执行这种错误程序来证明规则。

## 2. 分阶段构建时保留链接选项

```bash
clang++ -std=c++23 -g -O1 -fsanitize=address,undefined -Iinclude \
  -c src/math.cpp -o build/sanitized/math.o
clang++ -std=c++23 -g -O1 -fsanitize=address,undefined -Iinclude \
  -c src/test_math.cpp -o build/sanitized/test_math.o
clang++ -fsanitize=address,undefined \
  build/sanitized/math.o build/sanitized/test_math.o -o build/sanitized/hello_test
```

编译选项插入检查，最终链接选项接入运行库。
只给链接器增加 sanitizer 参数，不能为已编译的普通对象补上插桩。
工程里应对相关目标分别设置 `target_compile_options()` 和 `target_link_options()`。

### 对应的 CMake 配置

公共练习的[完整 CMakeLists.txt](../../examples/toolchain-basics/CMakeLists.txt)已提供 `ENABLE_SANITIZERS` 开关。
以下为相关字段；`example_targets` 是完整文件中已创建的库、程序和测试目标列表，不能单独保存为完整工程：

```cmake
option(ENABLE_SANITIZERS "Enable AddressSanitizer and UndefinedBehaviorSanitizer" OFF)
if(ENABLE_SANITIZERS)
    if(NOT CMAKE_CXX_COMPILER_ID MATCHES "Clang|GNU")
        message(FATAL_ERROR "This sanitizer example requires a supported Clang/GCC toolchain")
    endif()
    foreach(example_target IN LISTS example_targets)
        target_compile_options(${example_target} PRIVATE
            -g -O1 -fno-omit-frame-pointer -fsanitize=address,undefined)
        target_link_options(${example_target} PRIVATE -fsanitize=address,undefined)
    endforeach()
endif()
```

```bash
cmake -S . -B build/cmake-sanitized -G 'Unix Makefiles' \
  -DCMAKE_BUILD_TYPE=Debug -DENABLE_SANITIZERS=ON
cmake --build build/cmake-sanitized --parallel 4
ctest --test-dir build/cmake-sanitized --output-on-failure
```

该开关默认关闭，sanitizer 运行库仍需由所选工具链提供。

## 3. LLVM 覆盖率的三个阶段

使用同一套 LLVM 的编译器、`llvm-profdata` 和 `llvm-cov`。
本机安装路径如下，其他机器改为真实目录：

```bash
toolchain_llvm_bin=/opt/homebrew/opt/llvm@20/bin
mkdir -p build/coverage
"$toolchain_llvm_bin/clang++" -std=c++23 -Wall -Wextra -Wpedantic -g -O0 \
  -fprofile-instr-generate -fcoverage-mapping -Iinclude \
  src/main.cpp src/math.cpp -o build/coverage/hello
LLVM_PROFILE_FILE=build/coverage/hello.profraw ./build/coverage/hello
"$toolchain_llvm_bin/llvm-profdata" merge -sparse \
  build/coverage/hello.profraw -o build/coverage/hello.profdata
"$toolchain_llvm_bin/llvm-cov" show build/coverage/hello \
  -instr-profile=build/coverage/hello.profdata
"$toolchain_llvm_bin/llvm-cov" report build/coverage/hello \
  -instr-profile=build/coverage/hello.profdata
```

```text
编译插桩 → 运行生成 profraw → 汇总为 profdata → 对照原二进制与源码生成报告
```

报告中应能看到 `main()` 与 `add_one()` 的执行次数。
高行覆盖率不能证明检查有效，也不能证明边界输入正确。
多进程运行可在文件名中使用 `%p` 等占位符，避免覆盖原始记录。

## 4. GCC gcov 的最小流程

GNU GCC 常使用 `--coverage` 与 `gcov`；其数据格式和 LLVM 原生覆盖率流程不同。
本机未安装 GNU GCC，未运行 gcov。

以下针对已安装 GNU GCC 与匹配 gcov 的环境。分开编译，让 `.gcno` 名称与对象文件明确对应：

```bash
mkdir -p build/gcov
g++ -std=c++23 -Wall -Wextra -Wpedantic -g -O0 --coverage -fprofile-abs-path \
  -Iinclude -c src/main.cpp -o build/gcov/main.o
g++ -std=c++23 -Wall -Wextra -Wpedantic -g -O0 --coverage -fprofile-abs-path \
  -Iinclude -c src/math.cpp -o build/gcov/math.o
g++ --coverage build/gcov/main.o build/gcov/math.o -o build/gcov/hello
./build/gcov/hello
(cd build/gcov && gcov main.gcno math.gcno)
```

编译生成 `.gcno`，运行生成 `.gcda`，gcov 结合两者生成报告。
`-fprofile-abs-path` 保留源码绝对路径，便于在报告目录运行 gcov；它要求支持该参数的 GCC 版本。
这些文件与 LLVM 的 `.profraw`、`.profdata` 不互通。

## 5. 性能采样和编译缓存

| 目标 | 常见工具 | 本次执行情况 |
|---|---|---|
| Linux 性能采样 | `perf stat`、`perf record`、`perf report` | 未执行 |
| macOS 性能分析 | Instruments，Time Profiler | 未执行 |
| 编译缓存 | ccache、sccache | 未安装，未执行 |

性能分析使用接近实际运行的优化配置，不用 ASan 的耗时推断发布性能。
Linux 下已安装并获准使用 perf 时，可对实际程序运行 `perf stat ./程序`，再按问题选择采样事件。
编译缓存减少重复工作，不代替正确的依赖声明；CMake 可通过 `CMAKE_CXX_COMPILER_LAUNCHER` 配置缓存工具。

以下是已构建 Release 程序后的参考操作，本轮未执行。
Linux perf：

```bash
perf stat ./build/release/hello
perf record -g -o build/perf.data -- ./build/release/hello
perf report -i build/perf.data
```

短程序的启动开销和样本数会影响结果。先学会采集与查看，再用实际持续负载分析性能。
安装完整 Xcode 的 macOS 可使用 Instruments 或原生 xctrace：

```bash
xcrun xctrace list templates
xcrun xctrace record --template 'Time Profiler' \
  --output build/hello.trace --launch -- ./build/release/hello
```

编译缓存工具的最小 CMake 接入，二者选其一，首次配置时使用新目录：

```bash
export CCACHE_DIR="$PWD/build/ccache-cache"
cmake -S . -B build/with-ccache -G 'Unix Makefiles' \
  -DCMAKE_CXX_COMPILER_LAUNCHER=ccache
cmake --build build/with-ccache
ccache --show-stats
```

```bash
export SCCACHE_DIR="$PWD/build/sccache-cache"
cmake -S . -B build/with-sccache -G 'Unix Makefiles' \
  -DCMAKE_CXX_COMPILER_LAUNCHER=sccache
cmake --build build/with-sccache
sccache --show-stats
```

launcher 是编译器前的缓存程序，真正的编译器仍由 `CMAKE_CXX_COMPILER` 决定。
无源码变化时构建器可能根本不调用编译器，不要把“没有构建动作”误认为缓存命中。

## 6. 常见错误

| 现象 | 检查 |
|---|---|
| sanitizer 链接符号缺失 | 最终链接是否保留 sanitizer 参数，运行库是否安装 |
| 没有 profraw | 插桩是否启用、程序是否实际运行、输出目录是否可写 |
| 覆盖率数据不匹配 | 编译器与工具版本，以及报告对应的二进制是否已被重建 |
| 并行执行数据被覆盖 | 原始数据文件是否区分进程或任务 |

本项目已有[工程维护文章](../toolchain/05-project-maintenance-and-release.md)，进一步说明 CI、性能与缓存边界。

参考：[AddressSanitizer](https://clang.llvm.org/docs/AddressSanitizer.html) · [UndefinedBehaviorSanitizer](https://clang.llvm.org/docs/UndefinedBehaviorSanitizer.html) · [LLVM 覆盖率](https://clang.llvm.org/docs/SourceBasedCodeCoverage.html)。
