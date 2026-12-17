/*
文件：examples/19_history_and_compatibility/19_02_06_cpp14_typed_tuple_and_heterogeneous_lookup.cpp
示例：按类型读取 tuple，用其他键类型查 map
作用：在 string 键的 map 中直接用字符串字面量查 answer，按类型读取 tuple，并取得 shared_timed_mutex 的共享锁。
知识点：
  - std::get<T> 取出类型为 T 的元素；该类型在 tuple 中只能出现一次。
  - less<> 能比较不同的键类型，这让 find 不必先构造 string；这种查找称为异构查找。
  - C++14 提供 shared_timed_mutex 和 shared_lock，多个读者可以同时持有共享锁。
背景与标准：
  对应《A Tour of C++》第 3 版 §19.2.6（C++14 Standard-Library Components）；原书第 266 页。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++14；默认按 C++23 验证。
*/

#include <cassert>

import std;

int main()
{
    // tuple 中 int 和 string 各只有一个，所以 get<T> 能按类型取值；同一类型有两个就不能这样取。
    const std::tuple<int, std::string> value{42, "answer"};
    std::map<std::string, int, std::less<>> table{{"answer", 42}};

    // less<> 让 string 键能与字符串字面量比较，find 不必先创建 string；这叫异构查找。
    const auto found = table.find("answer");
    std::shared_timed_mutex mutex; // shared_timed_mutex 从 C++14 提供，shared_mutex 则从 C++17 才提供。

    // 离开作用域就释放共享锁；要写同一数据的线程必须先取得这把 mutex 的独占锁。
    std::shared_lock<std::shared_timed_mutex> lock{mutex};

    assert(found != table.end() && found->second == std::get<int>(value));

    std::cout << std::get<std::string>(value) << '=' << found->second << '\n';
}
