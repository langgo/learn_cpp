// 最低标准：C++11
// 对应《A Tour of C++》§9.2，原书第 96—98 页。
// vector 的连续存储、大小与容量、追加失效规则及独立复制。
#include <cassert>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

struct Shape; // 原书的指针元素类型；这里只存空指针，不需要完整定义。

struct Entry {
    std::string name;
    int number;
};

// 补齐 §8.5 的输入接口；失败不提交部分结果。
std::istream& operator>>(std::istream& input, Entry& entry)
{
    char character = '\0';
    if (input >> character && character == '{' &&
        input >> character && character == '"') {
        std::string name;
        bool closed = false;
        while (input.get(character)) {
            if (character == '"') { closed = true; break; }
            name += character;
        }
        int number = 0;
        if (closed && input >> character && character == ',' &&
            input >> number >> character && character == '}') {
            entry = {name, number};
            return input;
        }
    }
    input.setstate(std::ios_base::failbit);
    return input;
}

int main()
{
    // 普通 vector 连续保存元素；库可以采用不同增长策略，不保证固定扩容倍数。
    std::vector<int> values{1, 2, 3, 4};
    std::vector<std::string> empty;
    // 尺寸构造会创建 23 个元素；指针值初始化为 nullptr，而非未初始化地址。
    std::vector<Shape*> pointers(23);
    std::vector<double> repeated(32, 9.9);
    // 圆括号选择数量与填充值；花括号优先选择元素列表，两个结果大小不同。
    std::vector<int> sizes(4, 2);
    std::vector<int> elements{4, 2};
    assert(pointers.front() == nullptr);
    std::cout << "initial sizes: " << values.size() << ' ' << empty.size()
              << ' ' << pointers.size() << ' ' << repeated.size() << '\n';
    std::cout << "parentheses: " << sizes.size()
              << ", braces: " << elements.size() << '\n';

    // 先预留，再取得元素地址；容量足够时追加不移动原元素。
    // reserve 只增容量，不创建元素；若重新分配，之前保存的所有元素位置都会失效。
    values.reserve(8);
    // first 是观察指针，不拥有存储；vector 析构或后续重新分配后不能继续访问它。
    const int* first = &values.front();
    values.push_back(5);
    // 这次追加只把大小从 4 改为 5；原元素地址有效，但旧 end 仍会失效。
    // 中间插入、删除可能使其后位置失效，不能把本断言推广到所有修改。
    assert(first == &values.front() && *first == 1);
    std::cout << "size: " << values.size() << ", first: " << *first << '\n';

    std::vector<Entry> phone_book{
        {"David Hume", 123456}, {"Karl Popper", 234567},
        {"Bertrand Arthur William Russell", 345678}
    };
    // 沿用 §8.5 的带引号 Entry 格式，姓名中的空格不能被拆成单词。
    std::istringstream input{R"({"John Marwood Cleese",123456})"};
    for (Entry entry{}; input >> entry; )
        phone_book.push_back(entry);
    // 复制形成独立的 Entry 和 string；随后修改副本不会修改原条目。
    // 大容器复制可能昂贵；只读参数用 const 引用，需要转移资源时再考虑移动。
    auto copy = phone_book;
    copy[0].number = 999;
    assert(phone_book[0].number == 123456);
    std::cout << "original: " << phone_book[0].number
              << ", copy: " << copy[0].number << '\n';
    for (const auto& entry : phone_book)
        std::cout << entry.name << ": " << entry.number << '\n';
}
