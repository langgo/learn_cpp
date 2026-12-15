/*
文件：examples/07_templates/07_03_02_stateful_predicates_and_policy_objects.cpp
示例：保存阈值的函数对象与谓词参数
作用：为整数和字符串构造 LessThan 谓词，用同一统计函数计算满足条件的数量。
知识点：
  - LessThan 把阈值存进成员，用 operator() 比较每个输入值。
  - 函数模板对容器和谓词类型分别推导，使用各自的遍历与调用接口。
  - 阈值按值保存，字符串比较遵循 string 的字典序。
背景与标准：
  对应《A Tour of C++》第三版 §7.3.2，书第 94 页起。
  最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++17；主题：函数对象。
*/

#include <cassert>

import std;

// 把阈值复制到成员中；之后比较时使用这个副本，不要求原阈值变量继续存在。
template<typename T>
class LessThan {
public:
    explicit LessThan(const T& limit) : limit_(limit) {}

    bool operator()(const T& value) const { return value < limit_; }

private:
    T limit_;
};

// 读取容器中的每个元素，并调用传入的谓词副本；谓词必须能接收这个元素，返回结果必须能判断真假。
// 符合条件的数量不能超出 int 的范围。
template<typename Container, typename Predicate>
int count_matches(const Container& container, Predicate predicate)
{
    int result = 0;

    for (const auto& value : container)
        if (predicate(value)) ++result;
    return result;
}

int main()
{
    using namespace std::string_literals;
    LessThan integer_limit{42};

    // s 后缀使阈值类型推导为 string，比较文本内容而非字符指针地址。
    LessThan string_limit{"Backus"s};
    LessThan<std::string> explicit_string{"Naur"};
    std::vector<int> values{1, 42, 70};
    std::list<std::string> names{"Ada", "Dijkstra", "Zuse"};
    const int integers = count_matches(values, integer_limit);
    const int strings = count_matches(names, string_limit);

    assert(integers == 1 && strings == 1 && explicit_string("Ada"));

    std::cout << "below 42=" << integers << " below Backus=" << strings << '\n';
}
