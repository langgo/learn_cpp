// 对应《A Tour of C++》§4.2.3，初始化容器；原书第 38 页。
// 来源说明：存储对照：保留两个原始初始化列表与读取循环，std::vector 管理存储。
// 初始化列表创建容器，push_back 接收未知数量的输入，输入提取失败时结束读取。
// 最低所需标准：C++11。
#include <cstddef>
#include <cassert>
#include <initializer_list>
#include <iostream>
#include <sstream>
#include <vector>

class Vector {
public:
    // 让成员 vector 默认构造为空容器，为逐次追加准备有效对象。
    Vector() = default;
    // 花括号元素列表传入 C++11 的 initializer_list；成员 vector 复制元素并拥有独立存储。
    Vector(std::initializer_list<double> values) : elements_{values} {}
    // 每次追加实际创建一个元素并增加 size；重新分配时先前元素引用可能失效。
    void push_back(double value) { elements_.push_back(value); }
    std::size_t size() const noexcept { return elements_.size(); }
    double operator[](std::size_t index) const { return elements_.at(index); }
private:
    std::vector<double> elements_;
};

Vector read(std::istream& input) {
    Vector result;
    // 只有提取成功才追加；value 的作用域限定在循环，EOF 或格式错误都会结束循环。
    for (double value; input >> value;) { result.push_back(value); }
    // 按值返回局部容器，允许 NRVO；未省略时可使用成员支持的移动，不返回局部引用。
    return result;
}

void print(const Vector& values) {
    for (std::size_t index = 0; index != values.size(); ++index) {
        if (index != 0) { std::cout << ' '; }
        std::cout << values[index];
    }
    std::cout << '\n';
}

int main() {
    const Vector listed{1, 2, 3, 4, 5};
    print(listed);
    // 原书第二个列表保留混合浮点与整数初始化器。
    const Vector listed_fractions{1.23, 3.45, 6.7, 8};
    print(listed_fractions);
    std::istringstream input{"6 7 8 stop 9"};
    // stop 不是 double，读取在此失败，后面的 9 不会被追加；失败流状态保持。
    const Vector parsed = read(input);
    // 同时验证成功读取的元素数和格式失败状态，不把输入终止误判为所有文本都已解析。
    assert(parsed.size() == 3 && input.fail());
    print(parsed);
    std::cout << "format error=" << std::boolalpha << input.fail() << '\n';
}
