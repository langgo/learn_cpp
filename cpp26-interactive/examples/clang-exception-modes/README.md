# 同一个接口头供两种异常模式使用

`port.hpp` 提供不抛异常的 `try_port` 和普通声明 `read_port`。将包含 `throw` 的定义放在 `port.cpp`，让它在开启异常的编译单元中构建。禁止异常的客户只调用 `try_port`。

在互动教程目录运行：

```bash
lesson_build=.agents/clang-exception-modes/build
mkdir -p "$lesson_build"
clang++ -std=c++11 -Wall -Wextra -pedantic -fexceptions \
    -c examples/clang-exception-modes/port.cpp -o "$lesson_build/port.o"
clang++ -std=c++11 -Wall -Wextra -pedantic -fno-exceptions \
    -c examples/clang-exception-modes/modern.cpp -o "$lesson_build/modern.o"
clang++ -std=c++11 -Wall -Wextra -pedantic -fexceptions \
    -c examples/clang-exception-modes/legacy.cpp -o "$lesson_build/legacy.o"
clang++ "$lesson_build/modern.o" "$lesson_build/port.o" -o "$lesson_build/modern"
clang++ "$lesson_build/legacy.o" "$lesson_build/port.o" -o "$lesson_build/legacy"
"$lesson_build/modern"
"$lesson_build/legacy"
```

```text
default 80
bad port
```

在临时副本中将 `read_port` 定义用 `inline` 放回头文件，并在头文件中包含 `<stdexcept>`。再以 `-fno-exceptions` 编译 `modern.cpp`。即使客户从不调用它，Clang 也会在头文件的 `throw` 处报错。将定义移回实现文件后重新执行以上构建。
