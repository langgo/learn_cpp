/*
文件：examples/07_templates/07_04_02_dependent_value_types_and_string_maps.cpp
示例：依赖类型别名与字符串键映射
作用：从输入容器取出元素类型并复制数据，再用 StringMap<int> 保存整数计数。
知识点：
  - typename 告诉编译器 Container::value_type 是类型名，不是一个值。
  - 别名模板可以保留一部分参数并固定其余参数。
  - using 只是给已有类型再起一个名字，原来的操作和规则不变。
背景与标准：
  对应《A Tour of C++》第三版 §7.4.2，书第 100 页起。
  最低标准：C++23（标准库模块）；不使用模块导入时，可运行版本的最低标准为 C++11；主题：别名。
*/

#include <cassert>

import std;

// 还不知道 Container 是哪种容器，所以这里用 typename 明确告诉编译器 value_type 是类型名。
template<typename Container>
using ValueType = typename Container::value_type;

// 键类型固定为 string，只把映射值类型留给调用者指定。
template<typename Value>
using StringMap = std::map<std::string, Value>;

int main()
{
    std::vector<int> input{2, 3};

    // 从 input 的 value_type 得到 int，结果容器保存的仍是 int 元素。
    std::vector<ValueType<decltype(input)>> result(input.begin(), input.end());
    StringMap<int> counts{{"templates", 2}};

    static_assert(std::is_same<StringMap<int>, std::map<std::string, int>>::value,
                  "an alias does not create a new type");
    assert(result == input && counts.at("templates") == 2);

    std::cout << "value=" << result.front() << " count=" << counts.at("templates") << '\n';
}
