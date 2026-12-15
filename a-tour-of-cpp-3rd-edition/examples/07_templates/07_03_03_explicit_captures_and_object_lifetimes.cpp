/*
文件：examples/07_templates/07_03_03_explicit_captures_and_object_lifetimes.cpp
示例：Lambda 引用、值与对象快照捕获
作用：修改阈值变量和对象，比较引用捕获、值捕获、this 捕获及对象副本的观察结果。
知识点：
  - 引用捕获会读到 limit 的新值；值捕获保存创建 Lambda 时的 limit 副本。
  - 捕获 this 只保存对象地址，不会让原对象活得更久。
  - C++17 的 *this 捕获保存对象副本，可形成独立快照。
背景与标准：
  对应《A Tour of C++》第三版 §7.3.3，书第 95 页起。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17；主题：Lambda 表达式。
*/

#include <cassert>

import std;

struct Threshold {
    int value;

    // 返回的 Lambda 保存 this 指针，每次调用都读取原对象；原对象销毁后不能再调用。
    auto observe() { return [this] { return value; }; }

    // 保存对象副本，使结果不受原对象后续修改的影响。
    auto snapshot() const { return [*this] { return value; }; }
};

int main()
{
    int limit = 10;

    // 这个 Lambda 直接使用原来的 limit；最后一次调用结束前，limit 必须一直存在。
    auto reference = [&limit](int value) { return value < limit; };
    auto copy = [limit](int value) { return value < limit; };
    auto no_capture = [](int value) { return value * 2; };
    limit = 3;

    assert(!reference(5) && copy(5) && no_capture(2) == 4);

    Threshold threshold{7};
    auto observed = threshold.observe();
    auto saved = threshold.snapshot();

    // observed 会读到 9；saved 保存了之前的对象副本，所以仍读到 7。
    threshold.value = 9;

    assert(observed() == 9 && saved() == 7);

    std::cout << std::boolalpha << "reference=" << reference(5) << " copy=" << copy(5) << '\n';
    std::cout << "object=" << observed() << " snapshot=" << saved() << '\n';
}
