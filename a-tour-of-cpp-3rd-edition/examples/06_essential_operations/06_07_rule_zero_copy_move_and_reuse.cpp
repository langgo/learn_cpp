// 对应《A Tour of C++》第三版 §6.7；书内第 85 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。。
#include <cassert>
import std;

struct Dataset {
    std::string label;
    std::vector<int> values;
}; // 成员已经管理资源；本类不重复定义特殊成员。

Dataset make_dataset() { return {"values", {1, 2, 3}}; }

int main() {
    const Dataset original = make_dataset();
    Dataset copy = original;
    copy.values[0] = 9;
    Dataset target = std::move(copy);
    assert(original.values[0] == 1 && target.values[0] == 9);
    copy = make_dataset(); // 只要求移动后的对象可重新赋值，不依赖其此前的具体内容。
    assert(copy.values.size() == 3);
    std::cout << "original=" << original.values[0] << ", moved target=" << target.values[0] << '\n';
    std::cout << "reused=" << copy.label << ", size=" << copy.values.size() << '\n';
}
