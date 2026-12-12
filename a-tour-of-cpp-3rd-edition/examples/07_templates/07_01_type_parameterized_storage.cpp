// 对应《A Tour of C++》第三版 §7.1，书第 87 页起。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；主题：引言。
#include <cassert>
import std;

// 类型参数把存储接口与元素类型分开。
template<typename T>
struct Storage {
    std::vector<T> values;
    typename std::vector<T>::const_reference first() const { return values.at(0); }
};

int main()
{
    Storage<int> numbers{{4, 8}};
    Storage<std::string> words{{"templates", "types"}};
    Storage<bool> bits{{true, false}};
    // vector<bool> 的 const_reference 是 bool，读取结果按值保存。
    const bool bit = bits.first();
    assert(numbers.first() == 4 && words.first() == "templates" && bit);
    std::cout << numbers.first() << ' ' << words.first() << '\n';
    std::cout << std::boolalpha << "bit=" << bit << '\n';
}
