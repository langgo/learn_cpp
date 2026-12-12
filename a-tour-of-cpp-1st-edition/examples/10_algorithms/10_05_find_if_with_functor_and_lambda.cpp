// 最低标准：C++11
// 对应《A Tour of C++》§10.5，原书第 113—114 页。
// 以只读谓词选择首个匹配元素，阈值可由函数对象保存。
#include <algorithm>
#include <cassert>
#include <iostream>
#include <map>
#include <string>

// map 元素是 pair<const string, int>；用 value_type 精确接收可避免临时键值对转换。
using Scores = std::map<std::string, int>;

class GreaterThan {
public:
    // 函数对象按值保存阈值，不借用构造参数，也不需要修改容器元素。
    explicit GreaterThan(int threshold) : threshold_{threshold} {}
    // 谓词只读地判断映射值；调用运算符为 const，也不修改自身保存的阈值。
    bool operator()(const Scores::value_type& entry) const
    {
        return entry.second > threshold_;
    }
private:
    int threshold_;
};

int main()
{
    const Scores scores{{"Ada", 40}, {"Grace", 50}, {"Linus", 60}};
    // find_if 按迭代次序线性检查；map 的键序决定首个结果，不是按分数做树查询。
    const auto object_result = std::find_if(scores.begin(), scores.end(),
                                            GreaterThan{42});
    // lambda 表达同一局部条件；标准算法接收的是可调用对象，不限定函数对象写法。
    const auto lambda_result = std::find_if(scores.begin(), scores.end(),
        [](const Scores::value_type& entry) { return entry.second > 42; });
    // 先验证找到再使用 ->；两个位置相等说明两种谓词在此输入选择同一个首匹配元素。
    assert(object_result != scores.end() && object_result == lambda_result);
    if (object_result == scores.end() || object_result != lambda_result) return 1;
    std::cout << "first above 42: " << object_result->first
              << ' ' << object_result->second << '\n';
    const auto absent = std::find_if(scores.begin(), scores.end(), GreaterThan{100});
    // 没有满足条件的元素时返回输入末尾；不会创建一个空条目。
    assert(absent == scores.end());
    if (absent != scores.end()) return 1;
    std::cout << "above 100: not found\n";
}
