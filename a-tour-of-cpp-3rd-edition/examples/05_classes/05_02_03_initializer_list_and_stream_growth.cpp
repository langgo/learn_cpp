// 对应《A Tour of C++》第三版 §5.2.3；书内第 58 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。。
#include <cassert>
import std;

class NumberSequence {
public:
    NumberSequence() = default;
    NumberSequence(std::initializer_list<double> values) : elements_{values} {}
    void push_back(double value) { elements_.push_back(value); }
    std::size_t size() const noexcept { return elements_.size(); }
    double operator[](std::size_t index) const { return elements_.at(index); }
private:
    std::vector<double> elements_;
};

NumberSequence read_numbers(std::istream& input) {
    NumberSequence result;
    // 只追加成功读取的值；格式错误和 EOF 都终止循环。
    for (double value; input >> value;) { result.push_back(value); }
    return result; // 不返回局部对象的引用。
}

int main() {
    const NumberSequence listed{1, 2, 3, 4, 5};
    std::istringstream input{"1.5 2.5 3.5 stop"};
    const auto numbers = read_numbers(input);
    assert(listed.size() == 5 && numbers.size() == 3);
    std::cout << "listed=" << listed.size() << ", read=" << numbers.size() << '\n';
    std::cout << "last=" << numbers[2] << ", format failure=" << std::boolalpha << input.fail() << '\n';
}
