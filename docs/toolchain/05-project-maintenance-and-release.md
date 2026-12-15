# 05 工程维护与发布

维护一个工程，需要让开发者、CI 和使用者获得一致的构建入口，并分别验证源码、测试和安装产物。本章将前面的库实验整理为配置、构建、测试、安装与打包流程。

本章使用上一章的 `tour-package/producer`。独立阅读时可以复制[完整配套工程](../../examples/toolchain/tour-package/README.md)。命令采用 macOS/Linux 终端；CMake 要求 3.21+，C++ 按 C++23 模式验证。

## 1. 固定配置、构建和测试入口

进入实验的 `producer/`，创建 `CMakePresets.json`。它是严格 JSON，解释写在文件之外：

```json
{
  "version": 3,
  "configurePresets": [
    {
      "name": "dev",
      "generator": "Unix Makefiles",
      "binaryDir": "${sourceDir}/build/dev",
      "cacheVariables": {
        "CMAKE_BUILD_TYPE": "Debug",
        "BUILD_TESTING": "ON",
        "CMAKE_EXPORT_COMPILE_COMMANDS": "ON"
      }
    },
    {
      "name": "release",
      "inherits": "dev",
      "binaryDir": "${sourceDir}/build/release",
      "cacheVariables": { "CMAKE_BUILD_TYPE": "Release" }
    },
    {
      "name": "asan",
      "inherits": "dev",
      "binaryDir": "${sourceDir}/build/asan",
      "cacheVariables": {
        "CMAKE_CXX_FLAGS": "-g -O1 -fno-omit-frame-pointer -fsanitize=address,undefined",
        "CMAKE_EXE_LINKER_FLAGS": "-fsanitize=address,undefined"
      }
    }
  ],
  "buildPresets": [
    { "name": "dev", "configurePreset": "dev" },
    { "name": "release", "configurePreset": "release" },
    { "name": "asan", "configurePreset": "asan" }
  ],
  "testPresets": [
    { "name": "dev", "configurePreset": "dev" },
    { "name": "release", "configurePreset": "release" },
    { "name": "asan", "configurePreset": "asan" }
  ]
}
```

| 配置 | 用途 |
|---|---|
| `dev` | 调试、生成编译数据库和日常测试 |
| `release` | 优化构建和分发验证 |
| `asan` | 使用支持的 GCC/Clang 工具链进行地址与未定义行为检查 |
| `binaryDir` | 隔离不同配置的缓存和产物 |
| `buildPresets`、`testPresets` | 将构建与测试关联到同一配置 |

在 `producer/` 执行：

```bash
cmake --preset dev
cmake --build --preset dev --parallel 4
ctest --preset dev -N
ctest --preset dev --output-on-failure --no-tests=error
```

先确认列出了 `smoke` 测试，再查看测试结果。CTest 启动已有程序，不会自动构建它。
`--no-tests=error` 避免把“没有注册任何测试”当成成功。
本例通过返回值检查结果，Release 下也不会因 `NDEBUG` 跳过检查。

个人绝对路径放在 `CMakeUserPresets.json`，不提交本机缓存、编译数据库或构建产物。共享的是选项和行为，编译器与生成器仍须在运行环境中实际可用。

## 2. 把诊断放到独立配置

```bash
cmake --preset asan
cmake --build --preset asan --parallel 4
ctest --preset asan --output-on-failure --no-tests=error
```

本例只包含自己的库和测试，所以用 Preset 传递全局插桩参数。大型工程应将参数放到需要检查的目标上，避免无意影响第三方依赖；编译与最终链接都要启用对应运行库。

| 方法 | 能发现什么 | 不能由此证明什么 |
|---|---|---|
| 编译警告 | 部分类型、转换和使用问题 | 没有警告不代表行为正确 |
| clang-tidy / Static Analyzer | 选定规则和部分路径的静态问题 | 不能覆盖所有运行状态 |
| ASan / UBSan | 实际执行路径上的部分内存和未定义行为 | 不能证明全部输入安全 |
| TSan | 已执行并发路径中的竞争问题 | 不能与 ASan 合并，也不能替代同步设计 |
| 覆盖率 | 代码或分支是否执行 | 不能证明断言有效 |
| LLDB / GDB | 暂停时的变量、调用栈和执行路径 | 优化后变量可能消失；产物必须匹配 |

性能测量应使用接近部署的优化配置。Sanitizer 会改变运行开销，不用于估计 Release 性能。
具体检查命令另见[诊断工具入门](../toolchain-basics/17-sanitizers-and-coverage.md)。

## 3. 从同一入口建立 CI

本地命令通过后，CI 使用相同的配置、构建和测试步骤。先覆盖开发环境和真实目标，不必穷举所有编译器组合。

下面的 `.github/workflows/build.yml` 用于以 `tour-package/` 为仓库根目录的独立样例：根目录包含 `producer/` 和 `consumer/`。checkout 使用经官方 Git 标签核对的 v4 提交；更新时应重新检查 action 与运行器要求。

```yaml
name: build
on:
  push:
  pull_request:

permissions:
  contents: read

jobs:
  test:
    strategy:
      matrix:
        include:
          - os: ubuntu-24.04
            cxx: g++
          - os: macos-15
            cxx: clang++
    runs-on: ${{ matrix.os }}
    env:
      CXX: ${{ matrix.cxx }}
    steps:
      - uses: actions/checkout@11d5960a326750d5838078e36cf38b85af677262
      - name: Show tools
        run: |
          cmake --version
          "$CXX" --version
      - name: Build and test
        working-directory: producer
        run: |
          cmake --preset release
          cmake --build --preset release --parallel 4
          ctest --preset release --output-on-failure --no-tests=error
      - name: Validate installed package
        run: |
          cmake --install producer/build/release --prefix "$PWD/stage"
          cmake -S consumer -B build/consumer -DCMAKE_PREFIX_PATH="$PWD/stage"
          cmake --build build/consumer
          ./build/consumer/consumer
```

该流程同时检查源码测试和独立消费者。只有配置文件存在，不能证明 CI 已实际运行；执行状态另见[验证记录](VALIDATION.md)。
固定 action 提交也不固定运行器镜像、系统工具或依赖包。需要字节级可复现时，应进一步固定工具链与输入，并做独立干净构建比较。

## 4. 安装和打包之前验证产物

在 `producer/` 执行：

```bash
cmake --preset release
cmake --build --preset release --parallel 4
ctest --preset release --output-on-failure --no-tests=error
cmake --install build/release --prefix "$PWD/stage"
cpack --config build/release/CPackConfig.cmake -G TGZ -B build/packages
```

生产者已通过 `install()` 声明头文件、静态库与包配置，并包含 `CPack` 配置。本例固定归档名称为 `tour-math-1.0.0.tar.gz`，并关闭顶层包装目录，便于直接把解包目录作为安装前缀。
正式分发多个平台的产物时，还应在命名或目录中区分架构与平台。

```text
源码 / 构建树 → install() → 安装树 → CPack → 分发归档
```

在同一 `producer/` 目录中解包并验证消费者，使用全新的解包与构建目录：

```bash
mkdir -p build/unpacked
# 本例归档直接包含 include/ 和 lib/，无需猜测平台相关的顶层目录名。
tar -xzf build/packages/tour-math-1.0.0.tar.gz -C build/unpacked
cmake -S ../consumer -B build/consumer-from-package \
  -DCMAKE_PREFIX_PATH="$PWD/build/unpacked"
cmake --build build/consumer-from-package
./build/consumer-from-package/consumer
```

```text
answer = 42
```

解包验证使用的是归档内容，不继续链接原构建目录或此前的安装树。
CPack 只按安装规则收集文件，不会自动解决所有运行库、资源和目标环境差异。

| 分发对象 | 至少验证 |
|---|---|
| 应用 | 安装后的程序、资源、动态库与运行目录 |
| 库 | 头文件、二进制、导入目标、传递依赖与独立消费者 |
| 调试信息 | 与产物对应的 PDB、dSYM 或其他符号文件 |

本章打包的是静态库及其开发文件，不能把本机归档直接视为跨平台包。

## 5. 用证据定位维护问题

| 现象 | 第一步 |
|---|---|
| 本地通过、CI 失败 | 比较实际命令、工具版本、构建目录和依赖来源 |
| 修改头文件导致大量重编 | 检查公开头文件的传播范围与真实依赖 |
| 相同输入反复编译 | 确认构建依赖，再评估 ccache / sccache |
| 并行构建偶发缺文件 | 检查生成文件的输出和依赖声明 |
| 链接慢或产物大 | 测量链接阶段，再评估合适的链接器和 LTO |
| 安装或解包后找不到库 | 从实际安装位置检查运行时搜索路径 |

编译缓存减少重复工作，不替代正确的依赖关系和一次干净构建。重复清空缓存也不能解释问题。
发布记录应保留版本、工具链、依赖约束、测试与安装验证结果，便于从产物追溯构建输入。

## 参考资料

- [CMake Presets](https://cmake.org/cmake/help/v3.21/manual/cmake-presets.7.html)、[CTest](https://cmake.org/cmake/help/v3.21/manual/ctest.1.html)、[CPack](https://cmake.org/cmake/help/latest/manual/cpack.1.html)。
- [ASan](https://clang.llvm.org/docs/AddressSanitizer.html)、[TSan](https://clang.llvm.org/docs/ThreadSanitizer.html)、[LLVM 覆盖率](https://clang.llvm.org/docs/SourceBasedCodeCoverage.html)。
- [GitHub Actions 工作流语法](https://docs.github.com/en/actions/writing-workflows/workflow-syntax-for-github-actions)、[可复现构建](https://reproducible-builds.org/docs/source-date-epoch/)。
- [本系列验证记录](VALIDATION.md)。

[目录](README.md) · [上一章](04-build-and-dependency-management.md)
