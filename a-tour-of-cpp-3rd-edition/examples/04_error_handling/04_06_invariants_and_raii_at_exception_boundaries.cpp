// 对应《A Tour of C++》第三版 §4.6；书内第 51 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++14。。
#include <cassert>
import std;

class Job {
public:
    explicit Job(int units) : units_{units} {
        if (units <= 0) throw std::invalid_argument{"nonpositive job size"};
        std::cout << "acquire job\n";
    }
    ~Job() { std::cout << "release job\n"; }
    Job(const Job&) = delete;
    Job& operator=(const Job&) = delete;
    int units() const noexcept { return units_; }
private:
    int units_;
};

void work() {
    auto job = std::make_unique<Job>(2); // 所有权由对象管理，无需在 catch 中手写 delete。
    assert(job->units() == 2);
    throw std::runtime_error{"work incomplete"};
}

int main() {
    try { work(); }
    catch (const std::runtime_error& error) { std::cout << "boundary " << error.what() << '\n'; }
}
