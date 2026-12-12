// 对应《A Tour of C++》第三版 §7.4.2，书第 100 页起。
// 最低标准：C++23（标准库模块）；不含模块导入时的运行补充最低标准为 C++11；主题：别名。
#include <cassert>
import std;

template<typename Container>
using ValueType = typename Container::value_type;

template<typename Value>
using StringMap = std::map<std::string, Value>;

int main()
{
    std::vector<int> input{2, 3};
    // 关联类型使结果元素的类型随输入容器变化。
    std::vector<ValueType<decltype(input)>> result(input.begin(), input.end());
    StringMap<int> counts{{"templates", 2}};
    static_assert(std::is_same<StringMap<int>, std::map<std::string, int>>::value,
                  "an alias does not create a new type");
    assert(result == input && counts.at("templates") == 2);
    std::cout << "value=" << result.front() << " count=" << counts.at("templates") << '\n';
}
