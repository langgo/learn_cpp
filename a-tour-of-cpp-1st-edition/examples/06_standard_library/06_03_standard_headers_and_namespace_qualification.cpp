// 对应《A Tour of C++》§6.3，原书第 72—73 页。
// 来源说明：名称对照：原书的口号字符串见文档；本代码用功能名称和绝对值展示头文件来源。
// 学习重点：标准头文件、std 名称与 C 库适配。
// 最低标准：C++11。显式包含所用设施的头文件，并限定 std 名称。
#include <cassert>
// C 标准库的 C++ 风格头在 std 中提供相应名称；本例的整数 abs 由 cstdlib 声明。
#include <cstdlib>
#include <iostream>
#include <list>
// sstream 提供 istringstream、ostringstream；原书表中旧式 istrstream、ostrstream 名称不属于该头。
#include <sstream>
#include <string>

int main()
{
    // std:: 限定名称明确了标准库来源，无需依赖 using namespace std 或兼容头额外提供的全局名称。
    std::string language{"C++"};
    // list 保存三个独立字符串，范围遍历按其现有顺序访问，不会自动对名称排序。
    std::list<std::string> facilities{"string", "list", "stream"};
    std::ostringstream output;
    // 流通过各类型的插入操作拼接文本；std 名称可见性与流的格式行为是两个不同问题。
    output << language << ':';
    for (const auto& facility : facilities) output << ' ' << facility;
    assert(facilities.size() == 3);
    std::cout << output.str() << '\n';
    // 本例 -7 的绝对值能用 int 表示；不要把这个结果推广为所有整数边界都可安全取绝对值。
    std::cout << "abs(-7)=" << std::abs(-7) << '\n';
}
