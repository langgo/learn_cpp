// 对应《A Tour of C++》第三版 §4.2；书内第 44 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。。
#include <cassert>
import std;

class Samples {
public:
    explicit Samples(std::vector<double> values) : values_{std::move(values)} {}
    double& operator[](int index) {
        if (index < 0 || static_cast<std::size_t>(index) >= values_.size()) {
            throw std::out_of_range{"Samples::operator[]"}; // 检测失败后不访问存储。
        }
        return values_[static_cast<std::size_t>(index)];
    }
private:
    std::vector<double> values_;
};

class ScopeNotice {
public:
    explicit ScopeNotice(const char* name) : name_{name} { std::cout << "enter " << name_ << '\n'; }
    ~ScopeNotice() { std::cout << "leave " << name_ << '\n'; }
    ScopeNotice(const ScopeNotice&) = delete;
    ScopeNotice& operator=(const ScopeNotice&) = delete;
private:
    const char* name_;
};

void compute(Samples& samples) {
    ScopeNotice scope{"compute"};
    samples[3] = 99;
    std::cout << "unreachable\n";
}
void forward(Samples& samples) {
    ScopeNotice scope{"forward"};
    compute(samples); // 不能恢复的中间函数不设置 catch。
}

int main() {
    Samples samples{{4, 9, 16}};
    try { forward(samples); }
    catch (const std::out_of_range& error) {
        std::cout << "caught " << error.what() << '\n';
    }
    assert(samples[1] > 8.9 && samples[1] < 9.1);
    std::cout << "continued\n";
}
