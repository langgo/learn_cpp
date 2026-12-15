#include <iostream>
#include <array>
#include <string>
#include <utility>

struct Notebook {
    std::string title;
    std::array<int, 2> scores;
    // 没有手写析构、复制或移动，成员管理自己的资源。
};

int main() {
    Notebook original{"C++", {3, 5}};
    Notebook copy = original;
    copy.scores[0] = 9;
    Notebook moved = std::move(copy);
    std::cout << original.scores[0] << " " << moved.scores[0] << " " << moved.title
              << "\n";
    copy.title = "reset";
    copy.scores[0] = 7;
    std::cout << copy.title << " " << copy.scores[0] << "\n";
}
