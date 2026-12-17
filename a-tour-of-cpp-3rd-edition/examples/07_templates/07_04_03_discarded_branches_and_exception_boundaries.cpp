/*
文件：examples/07_templates/07_04_03_discarded_branches_and_exception_boundaries.cpp
示例：编译期分支与完整异常处理边界
作用：更新整数和字符串，在字符串为空时捕获异常，并按类型选择逻辑大小计算。
知识点：
  - 编译器根据 T 选择 if constexpr 的一个分支，不会为这个实例生成另一条依赖分支。
  - 为具体类型生成代码时，不生成被排除的依赖分支，但整段代码仍必须语法正确。
  - 异常处理必须构成完整的语法结构，类型特征不保证被调用函数一定不抛异常。
背景与标准：
  对应《A Tour of C++》第三版 §7.4.3，书第 101 页起。
  最低标准：C++23（标准库模块）；不使用模块导入时，可运行版本的最低标准为 C++17；主题：编译期 if。
*/

#include <cassert>

import std;

// 直接给 target 加一；结果不能超出 int 的范围。
void process(int& target) { ++target; }

// 空字符串抛 runtime_error，否则追加感叹号。
void process(std::string& target)
{
    if (target.empty()) throw std::runtime_error{"empty string"};
    target += '!';
}

// 选中的分支必须能调用 process(target)；else 分支只处理 runtime_error，其他异常仍交给调用者。
template<typename T>
void update(T& target)
{
    // 该特征只决定本例走哪条路径；可平凡复制并不意味着任意 process 调用都不会抛异常。
    if constexpr (std::is_trivially_copyable_v<T>) {
        process(target);
        std::cout << "direct\n";
    } else {
        // try/catch 必须完整地属于同一个分支，不能按条件拆开再拼接。
        try { process(target); std::cout << "guarded\n"; }
        catch (const std::runtime_error&) { std::cout << "caught empty string\n"; }
    }
}

// 整数按一个值处理，返回 1；其他类型必须能在 const 对象上调用 size()，并把结果以 size_t 返回。
template<typename T>
std::size_t logical_size(const T& value)
{
    // T 是 int 时，只选 return 1；不会为这个实例检查 value.size() 是否存在。
    if constexpr (std::is_integral_v<T>) return 1;
    else return value.size();
}

int main()
{
    int number = 4;
    std::string word = "type";
    std::string empty;
    update(number);
    update(word);
    update(empty);

    assert(number == 5 && word == "type!");
    assert(logical_size(number) == 1 && logical_size(word) == 5);

    std::cout << number << ' ' << word << '\n';
}
