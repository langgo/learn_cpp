// 对应《A Tour of C++》第 3 版 §1.5，原书第 9–10 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++14；教学重点见本节文档。

#include <cassert>
import std;

std::vector<int> values{1, 2};

struct Record {
    std::string name;
    explicit Record(std::string text) : name{std::move(text)}
    {
        std::cout << "construct " << name << '\n';
    }
    ~Record() { std::cout << "destroy " << name << '\n'; }
};

void inspect(int argument)
{
    const std::string motto{"Who dares wins"};
    // 所有者是局部对象；其管理的 Record 是动态存储期的无名对象。
    const auto owner = std::make_unique<Record>("Hume");
    assert(argument == 2 && owner->name == "Hume");
    std::cout << "local: " << motto << ", argument = " << argument << '\n';
}

int main()
{
    inspect(static_cast<int>(values.size()));
    // inspect 返回前，owner 已负责销毁 Record。
    std::cout << "back in main\n";
}
