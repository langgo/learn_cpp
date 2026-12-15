# 库安装、导出与维护实验

对应[构建与依赖管理](../../../docs/toolchain/04-build-and-dependency-management.md)和[工程维护与发布](../../../docs/toolchain/05-project-maintenance-and-release.md)。
生产者实现一个小库，消费者通过安装后的 CMake 包配置使用它。

## 文件与标准

```text
producer/
  CMakeLists.txt
  CMakePresets.json
  TourMathConfig.cmake.in
  include/tour_math.hpp
  src/tour_math.cpp
  src/test.cpp
consumer/
  CMakeLists.txt
  main.cpp
.github/workflows/build.yml
```

要求 CMake 3.21+ 和支持 C++23 模式的工具链。库对外声明支持 C++11 及以后的消费标准，生产者实现与消费者按 C++23 编译。
ASan Preset 另需支持该运行库的 GCC/Clang。

## 安装并消费

从本目录执行：

```bash
cmake -S producer -B build/producer -DCMAKE_BUILD_TYPE=Release
cmake --build build/producer
ctest --test-dir build/producer --output-on-failure --no-tests=error
cmake --install build/producer --prefix "$PWD/stage"
cmake -S consumer -B build/consumer -DCMAKE_PREFIX_PATH="$PWD/stage"
cmake --build build/consumer
./build/consumer/consumer
```

```text
answer = 42
```

## 使用 Presets 和打包

```bash
cd producer
cmake --preset release
cmake --build --preset release --parallel 4
ctest --preset release --output-on-failure --no-tests=error
cpack --config build/release/CPackConfig.cmake -G TGZ -B build/packages
```

`dev`、`release`、`asan` 分别使用独立构建目录。
归档包含静态库、公开头文件和导入目标；解包后应重新构建消费者验证。

CI 文件用于把本目录内容复制为独立仓库的情形。它没有配置到 learn_cpp 的仓库根目录，也不表示 CI 已实际运行。
工具版本、检查结果和未验证分支见[验证记录](../../../docs/toolchain/VALIDATION.md)。
