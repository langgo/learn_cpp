// 对应《A Tour of C++》第三版 §5.4；书内第 62 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。。
#include <cassert>
import std;

class Speaker {
public:
    virtual int code() const noexcept { return 1; }
    virtual ~Speaker() = default;
};

class SpecialSpeaker final : public Speaker {
public:
    int code() const noexcept override { return 2; }
};

int read_code(const Speaker& speaker) { return speaker.code(); }

int main() {
    SpecialSpeaker special;
    const Speaker& interface = special;
    const int dynamic_code = read_code(interface);
    // 显式使用基类限定名，调用基类实现并跳过虚分派。
    const int base_code = special.Speaker::code();
    assert(dynamic_code == 2 && base_code == 1);
    std::cout << "virtual=" << dynamic_code << ", qualified=" << base_code << '\n';
}
