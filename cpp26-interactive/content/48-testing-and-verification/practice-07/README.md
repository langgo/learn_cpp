# 多文件验证

网页使用可独立编译的 [main.cpp](main.cpp)。拆分版本包括接口头 [calc.hpp](split/calc.hpp)、函数实现 [calc.cpp](split/calc.cpp) 和主文件 [main.cpp](split/main.cpp)。

从互动教程目录运行。依次检查主文件的语法、观察缺定义的链接诊断，再用两个源文件构建可执行程序。

```bash
lesson_dir=content/48-testing-and-verification/practice-07
build_dir="$lesson_dir/.agents/local/build"
mkdir -p "$build_dir"
clang++ -std=c++11 -Wall -Wextra -pedantic -fsyntax-only "$lesson_dir/split/main.cpp"
# 预期链接错误，缺少 calc::add 和 calc::multiply 的定义。
clang++ -std=c++11 "$lesson_dir/split/main.cpp" -o "$build_dir/missing"
clang++ -std=c++11 -Wall -Wextra -pedantic "$lesson_dir/split/main.cpp" \
  "$lesson_dir/split/calc.cpp" -o "$build_dir/practice"
"$build_dir/practice" < "$lesson_dir/stdin.txt"
```

```text
sum=5 product=6
```

复用网页练习的全部输入。两个十进制整数字段用空白分隔，允许显式正负号。每次运行后用 `diff` 对比对应的参考输出。

```bash
for input in "$lesson_dir"/cases/*.stdin; do
  "$build_dir/practice" < "$input" > "$build_dir/actual.txt" || break
  diff -u "${input%.stdin}.stdout" "$build_dir/actual.txt" || break
done
```
