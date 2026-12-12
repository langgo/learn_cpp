// 对应《A Tour of C++》第三版 §6.1；书内第 71 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。。
#include <cassert>
import std;

struct Record {
    std::string name;
    std::vector<int> values;
}; // 没有自定义特殊成员，成员自动管理各自资源。

Record make_record() { return {"sample", {1, 2, 3}}; }

int main() {
    Record original = make_record();
    Record copy = original; // 初始化新对象，逐个拷贝成员。
    copy.values[0] = 9;
    Record target;
    target = std::move(copy); // 已有对象使用移动赋值。
    assert(original.values[0] == 1 && target.values[0] == 9);
    std::cout << original.name << ": original=" << original.values[0]
              << ", target=" << target.values[0] << '\n';
    copy = make_record(); // 移动后的标准容器仍可重新赋值。
    assert(copy.values.size() == 3);
}
