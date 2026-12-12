// 对应《A Tour of C++》§5.1，原书第 59 页。
// 来源说明：补充示例：原书引言没有 Box 类，本代码展示类型参数实例化。
// 学习重点：类型参数把一般接口实例化为具体类型。
// 最低标准：C++11。类型参数保留元素的实际类型。
#include <cassert>
#include <iostream>
#include <string>
#include <vector>

// T 将存储类型与通用接口分开；实例化后，成员 value_ 仍保留具体类型。
template<typename T>
class Box {
public:
    // explicit 禁止把 T 隐式转换为 Box；参数虽按引用传入，成员仍由该参数拷贝构造。
    explicit Box(const T& value) : value_(value) {}
    // 返回只读引用避免复制；引用的有效期受所属 Box 对象的生命周期限制。
    const T& get() const { return value_; }
private:
    T value_;
};

int main()
{
    // Box<int> 与 Box<string> 是不同类型，不靠运行期类型标记区分元素。
    Box<int> number{42};
    Box<std::string> word{"template"};
    // 容器保存 Box<int> 对象；从 number 初始化首元素会复制对象，而不是借用它。
    std::vector<Box<int>> numbers{number, Box<int>{7}};
    // 断言核对两个独立元素的值；这里的模板实例化保留了整数加法语义。
    assert(numbers[0].get() + numbers[1].get() == 49);
    std::cout << number.get() << ' ' << word.get() << '\n';
    std::cout << "sum=" << numbers[0].get() + numbers[1].get() << '\n';
}
