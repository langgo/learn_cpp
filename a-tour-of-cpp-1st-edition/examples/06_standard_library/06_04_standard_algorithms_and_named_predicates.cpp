// 对应《A Tour of C++》§6.4，原书第 74 页。
// 来源说明：补充示例：原书 Advice 没有姓名程序，本代码应用标准算法与具名谓词建议。
// 学习重点：优先复用标准库，并用具名规则补充应用语义。
// 最低标准：C++11。用标准算法配合具名业务操作。
#include <algorithm>
#include <cassert>
#include <iostream>
#include <string>
#include <vector>

// 为业务规则命名，由标准算法负责遍历；谓词通过 const 引用读取字符串，不修改元素，也不复制文本。
bool has_long_name(const std::string& name)
{
    // size 统计 char 元素数，这个阈值适用于本例 ASCII 名称，不是通用 Unicode 字符计数。
    return name.size() > 3;
}

int main()
{
    // 优先用标准容器保存数据，同时保留应用自身的判定条件；标准库并不替应用决定什么叫长名称。
    const std::vector<std::string> names{"Ada", "Bjarne", "Grace"};
    // count_if 只需读取完整范围，不要求预先排序；复用标准算法而不再实现一次计数循环。
    const auto count = std::count_if(names.begin(), names.end(), has_long_name);
    // Ada 不满足长度阈值，Bjarne 与 Grace 满足；断言核对库算法与业务谓词组合后的具体结果。
    assert(count == 2);
    std::cout << "long names=" << count << '\n';
}
