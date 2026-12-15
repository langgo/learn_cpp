# 链接后面的点点分量

在支持符号链接的 POSIX 文件系统上，从教程目录执行。程序需要 C++17。首次运行时使用一个新的实验目录。

```bash
mkdir -p .agents/filesystem-paths/run/demo/{site,archive/run}
printf '%s\n' live > .agents/filesystem-paths/run/demo/site/config.txt
printf '%s\n' archived > .agents/filesystem-paths/run/demo/archive/config.txt
ln -s ../archive/run .agents/filesystem-paths/run/demo/site/current
clang++ -std=c++17 -Wall -Wextra -pedantic examples/filesystem-paths/main.cpp \
  -o .agents/filesystem-paths/run/check-paths
(cd .agents/filesystem-paths/run && ./check-paths)
```

```text
archived live
archive
```

直接打开时，文件系统先跟随 `current` 到 `archive/run`，再处理 `..`。先做 `lexically_normal()` 时，路径值变成 `demo/site/config.txt`。对原路径调用 `canonical`，所得绝对路径的父目录名是 `archive`。
