// 对应《A Tour of C++》第三版 §6.5.2；书内第 83 页。
// 教程运行补充：原书片段、原数据及必要修正见对应文档；本文件补齐运行与验证上下文。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11。。
#include <cassert>
import std;

class Numbers {
public:
    Numbers(std::initializer_list<int> values) : values_{values} {}
    std::size_t size() const noexcept { return values_.size(); }
    int& operator[](std::size_t index) { return values_.at(index); }
    std::vector<int>::iterator begin() noexcept { return values_.begin(); }
    std::vector<int>::iterator end() noexcept { return values_.end(); }
    std::vector<int>::const_iterator begin() const noexcept { return values_.begin(); }
    std::vector<int>::const_iterator end() const noexcept { return values_.end(); }
    std::vector<int>::const_iterator cbegin() const noexcept { return values_.cbegin(); }
    std::vector<int>::const_iterator cend() const noexcept { return values_.cend(); }
private:
    std::vector<int> values_;
};

int main() {
    Numbers numbers{3, 1, 2};
    for (std::size_t index = 0; index < numbers.size(); ++index) { numbers[index] *= 2; }
    for (auto it = numbers.begin(); it != numbers.end(); ++it) { *it += 1; }
    std::sort(numbers.begin(), numbers.end()); // 本序列提供随机访问迭代器。
    assert(std::is_sorted(numbers.cbegin(), numbers.cend()));
    const Numbers& view = numbers;
    std::cout << "size=" << view.size() << ':';
    for (int value : view) { std::cout << ' ' << value; }
    std::cout << '\n';
}
