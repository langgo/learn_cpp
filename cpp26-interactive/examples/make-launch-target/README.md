# 同名文件与 Make 的启动目标

在教程目录复制这个小工程，再用第二份构建文件移除伪目标声明。

```bash
mkdir -p .agents/make-launch-target/run
cp examples/make-launch-target/{Makefile,main.cpp} .agents/make-launch-target/run/
cd .agents/make-launch-target/run
sed '/^\.PHONY:/d' Makefile > ordinary.mk
make launcher
touch start
make -f ordinary.mk start
make start
```

GNU Make 3.81 在普通构建文件中报告 `start` 已是最新状态，未运行程序。声明 `.PHONY: start` 的构建文件执行 `./launcher`，程序输出 `ready`。两次都可以重用已经生成的 `launcher`。

## 产物目录只约束创建顺序

继续在实验副本的 `.agents/make-launch-target/run` 目录操作。把下面这个构建文件保存为 `directories.mk`。

```make
out/app: main.cpp | out
	$(CXX) -std=c++98 -Wall -Wextra -pedantic main.cpp -o out/app

out:
	mkdir -p out
```

```bash
make -f directories.mk out/app
./out/app
sleep 1
touch out/log.txt
make -f directories.mk out/app
```

首次构建先创建 `out`，程序输出 `ready`。新增日志会更新时间戳，但竖线后的目录只约束准备顺序，第二次构建保留已有的 `out/app`。在另一个干净副本去掉竖线再执行同样步骤，更新目录时间会使普通依赖触发重编。

## 让不同编译配置各用一个产物

从教程目录开始。实验用目标专属变量设置宏，让两个启动目标先共用一个二进制。

```bash
mkdir -p .agents/make-launch-target/variants
cd .agents/make-launch-target/variants
cat > main.cpp <<'CPP'
#include <iostream>
int main() { std::cout << TRACE << '\n'; }
CPP
cat > shared.mk <<'MAKE'
.PHONY: quiet trace
quiet: CPPFLAGS = -DTRACE=0
quiet: tool
	@./tool
trace: CPPFLAGS = -DTRACE=1
trace: tool
	@./tool

tool: main.cpp
	@$(CXX) $(CPPFLAGS) -std=c++98 -Wall -Wextra -pedantic $< -o $@
MAKE
make -s -B -f shared.mk quiet trace
make -s -B -f shared.mk trace quiet
```

两次启动分别得到 `0 0` 和 `1 1`。每个 Make 进程只构建共有的 `tool` 一次。拆成两个目标后，各自使用目标专属变量。

```bash
cat > distinct.mk <<'MAKE'
.PHONY: quiet trace
quiet: CPPFLAGS = -DTRACE=0
quiet: tool-quiet
	@./tool-quiet
trace: CPPFLAGS = -DTRACE=1
trace: tool-trace
	@./tool-trace

tool-quiet tool-trace: main.cpp
	@$(CXX) $(CPPFLAGS) -std=c++98 -Wall -Wextra -pedantic $< -o $@
MAKE
make -s -B -f distinct.mk quiet trace
make -s -B -f distinct.mk trace quiet
```

这次输出分别为 `0 1` 和 `1 0`。启动顺序改变后，配置仍与各自的产物对应。

## 删除失败配方留下的目标

从教程目录新建实验副本。下例在检查之前写入目标文件，便于观察失败留下的结果。

```bash
mkdir -p .agents/make-launch-target/failure
cd .agents/make-launch-target/failure
printf '%s\n' ready > config.txt
cat > Makefile <<'MAKE'
status.txt: config.txt
	printf 'unchecked\n' > $@
	test "$(CHECK_OK)" = yes
	cp $< $@
MAKE
make status.txt CHECK_OK=no
make status.txt CHECK_OK=yes
cat status.txt
```

第一次检查失败。第二次调用看到更新后的目标，仍留下 `unchecked`。给构建文件增加失败清理规则，再从干净目标开始对照。

```bash
printf '.DELETE_ON_ERROR:\n' >> Makefile
rm -f status.txt
make status.txt CHECK_OK=no
make status.txt CHECK_OK=yes
cat status.txt
```

失败后 Make 删除已改动的目标。第二次调用重建它，输出 `ready`。

## 依赖文件改变默认目标

从教程目录建立独立实验。首次运行前不存在 `app.d`，默认目标为 `all`。

```bash
mkdir -p .agents/make-launch-target/default-goal
cd .agents/make-launch-target/default-goal
cat > app.cpp <<'CPP'
#include <iostream>
int main() { std::cout << "ready\n"; }
CPP
cat > Makefile <<'MAKE'
-include app.d

all: app

app: app.o
	$(CXX) app.o -o app

app.o: app.cpp
	$(CXX) -std=c++98 -Wall -Wextra -pedantic -MMD -c app.cpp -o app.o
MAKE
make
./app
rm -f app
make
```

首次启动输出 `ready`。第二次 Make 从已有的 `app.d` 读到的首项是 `app.o`，报告它已是最新状态。被删掉的 `app` 仍未生成。

```bash
printf '\n.DEFAULT_GOAL := all\n' >> Makefile
make
./app
```

重新链接成功，输出 `ready`。也可把 `all` 规则放到包含依赖文件的指令之前。

## 让启动命令使用切换后的目录

在教程目录运行。程序总读取当前工作目录中的 `limit.txt`，两种配方使用同一个二进制。

```bash
lesson_launch=.agents/make-launch/cwd
mkdir -p "$lesson_launch/staging"
printf '3\n' > "$lesson_launch/limit.txt"
printf '9\n' > "$lesson_launch/staging/limit.txt"
cat > "$lesson_launch/main.cpp" <<'CPP'
#include <fstream>
#include <iostream>

int main() {
    int limit{};
    std::ifstream input("limit.txt");
    if (!(input >> limit)) return 1;
    std::cout << limit << '\n';
}
CPP
cat > "$lesson_launch/Makefile" <<'MAKE'
.PHONY: split combined
split:
	@cd staging
	@./show_limit
combined:
	@cd staging && ../show_limit
MAKE
clang++ -std=c++11 -Wall -Wextra -pedantic "$lesson_launch/main.cpp" -o "$lesson_launch/show_limit"
make -s -C "$lesson_launch" split
make -s -C "$lesson_launch" combined
```

```text
3
9
```

默认每个配方逻辑行由独立 shell 执行。`split` 中第一行更改的目录只在这个 shell 中有效。`combined` 用 `&&` 保持两条命令在同一逻辑行，切换成功后才启动程序。[GNU Make 配方执行](https://www.gnu.org/software/make/manual/html_node/Execution.html)

## 重链接仍需提供未更新的目标文件

在教程目录运行。`main.cpp` 调用 `quota.cpp` 定义的 `slot_limit`，启动时用退出状态检查返回值。

```bash
lesson_relink=.agents/make-launch/relink
mkdir -p "$lesson_relink"
cat > "$lesson_relink/main.cpp" <<'CPP'
int slot_limit();
int main() { return slot_limit() == 3 ? 0 : 1; }
CPP
printf 'int slot_limit() { return 3; }\n' > "$lesson_relink/quota.cpp"
cat > "$lesson_relink/Makefile" <<'MAKE'
CXXFLAGS := -std=c++23 -Wall -Wextra -pedantic
app: main.o quota.o
	$(CXX) $^ -o $@
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@
MAKE
make -B -C "$lesson_relink" CXX=clang++
"$lesson_relink/app"
sed 's/\$\^/$?/' "$lesson_relink/Makefile" > "$lesson_relink/changed.mk"
make -C "$lesson_relink" -f changed.mk -W main.o CXX=clang++
```

最后一次构建模拟只有 `main.o` 更新。`$?` 让链接器只收到 `main.o`，因此找不到 `slot_limit()`。仍用 `$^` 传入两份依赖即可重建。

```bash
lesson_relink=.agents/make-launch/relink
make -C "$lesson_relink" -W main.o CXX=clang++
"$lesson_relink/app"
```

再次启动退出状态为 0。[GNU Make 自动变量](https://www.gnu.org/software/make/manual/html_node/Automatic-Variables.html)

## 为同一目标追加依赖时保留编译配方

在教程目录运行。第二条同名规则可只添加依赖。如果它也提供配方，就会覆盖第一条配方。

```bash
lesson_dup=.agents/make-launch/duplicate-rules
mkdir -p "$lesson_dup"
printf '#include <cstdio>\nint main() { std::puts("checked"); }\n' > "$lesson_dup/check.cpp"
printf 'ready\n' > "$lesson_dup/stamp.txt"
cat > "$lesson_dup/Makefile" <<'MAKE'
check: check.cpp
	$(CXX) -std=c++11 -Wall -Wextra -pedantic check.cpp -o check
	./check

check: stamp.txt
ifneq ($(FIX),1)
	@cat stamp.txt
endif
MAKE
rm -f "$lesson_dup/check"
make -C "$lesson_dup" CXX=clang++
test ! -f "$lesson_dup/check"
make -C "$lesson_dup" CXX=clang++ FIX=1
```

原版发出配方覆盖警告，打印 `ready`，未生成 `check`。`FIX=1` 去掉第二份配方后，Make 保留 `stamp.txt` 依赖，生成程序并启动，输出 `checked`。[GNU Make 同名规则](https://www.gnu.org/software/make/manual/html_node/Multiple-Rules.html)

## 已删除的头还留在依赖文件时怎样恢复

在教程目录运行。两次初始编译都用 `-MMD`，只有 `yes` 路径同时用 `-MP`。将现有目标文件与程序的时间调早，保证各次文件变化在旧版 Make 上也能被识别。

```bash
lesson_dep=.agents/make-launch/missing-header
for mode in no yes; do
  lesson_case="$lesson_dep/$mode"
  mkdir -p "$lesson_case"
  rm -f "$lesson_case"/{app,main.o,main.d}
  printf 'constexpr int port = 80;\n' > "$lesson_case/legacy.hpp"
  printf '#include <cstdio>\n#include "legacy.hpp"\nint main() { std::printf("%%d\\n", port); }\n' > "$lesson_case/main.cpp"
  cat > "$lesson_case/Makefile" <<'MAKE'
app: main.o
	$(CXX) $^ -o $@
main.o: main.cpp
	$(CXX) -std=c++11 -Wall -Wextra -pedantic -MMD $(DEPFLAGS) -c $< -o $@
-include main.d
MAKE
  lesson_flags=
  if test "$mode" = yes; then lesson_flags=-MP; fi
  make -C "$lesson_case" CXX=clang++ DEPFLAGS="$lesson_flags"
  "$lesson_case/app"
  printf '#include <cstdio>\nint main() { std::puts("443"); }\n' > "$lesson_case/main.cpp"
  touch -t 200001010000 "$lesson_case/app" "$lesson_case/main.o"
  rm "$lesson_case/legacy.hpp"
  if test "$mode" = no; then
    if make -C "$lesson_case" -W main.cpp CXX=clang++; then exit 1; fi
    rm "$lesson_case/main.d"
  fi
  make -C "$lesson_case" -W main.cpp CXX=clang++ DEPFLAGS="$lesson_flags"
  "$lesson_case/app"
done
```

两次初始程序都输出 `80`。未用 `-MP` 的旧依赖文件仍列出 `legacy.hpp`，Make 先报 `No rule to make target`。删除旧 `main.d` 后重编、重链接，输出 `443`。一开始用 `-MP` 时，旧依赖文件为头文件保留了空规则，删头后可直接重编、重链接并输出 `443`。[GCC 的 -MP 选项](https://gcc.gnu.org/onlinedocs/gcc/Preprocessor-Options.html#index-MP)
## 配额参数取环境值还是命令行值

GNU Make 会导入环境变量。本实验使用普通赋值，再只改成条件赋值。每次运行都重新编译、链接和启动，以便直接观察传给编译器的值。

```bash
mkdir -p .agents/make-launch-target
lesson_probe=$(mktemp -d .agents/make-launch-target/variable-origin.XXXXXX)
cat > "$lesson_probe/quota.cpp" <<'CPP'
#include <iostream>
int main() { std::cout << QUOTA << '\n'; }
CPP
cat > "$lesson_probe/Makefile" <<'MAKEFILE'
CXX := clang++
QUOTA = 3
.PHONY: check
check:
	$(CXX) -Wall -Wextra -Wpedantic -DQUOTA=$(QUOTA) quota.cpp -o quota
	./quota
MAKEFILE
env -u QUOTA make -C "$lesson_probe" check
QUOTA=9 make -C "$lesson_probe" check
make -C "$lesson_probe" check QUOTA=9
python3 - "$lesson_probe/Makefile" <<'PY'
from pathlib import Path
import sys

path = Path(sys.argv[1])
path.write_text(path.read_text().replace("QUOTA = 3", "QUOTA ?= 3"))
PY
env -u QUOTA make -C "$lesson_probe" check
QUOTA=9 make -C "$lesson_probe" check
make -C "$lesson_probe" check QUOTA=9
```

普通赋值的三次输出为 `3`、`3`、`9`。默认未启用 `-e` 时，项目内的普通赋值覆盖环境变量，命令行变量覆盖普通赋值。改成 `?=` 后只在变量未定义时提供 `3`，环境值也可生效，三次输出为 `3`、`9`、`9`。[环境变量](https://www.gnu.org/software/make/manual/html_node/Environment.html) · [命令行覆盖](https://www.gnu.org/software/make/manual/html_node/Overriding.html)
