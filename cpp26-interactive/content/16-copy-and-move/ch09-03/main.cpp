#include <iostream>
#include <string>

struct Note {
    // 资源由成员管理，外层类通常无需手写释放、拷贝或移动操作。
    std::string text;
};

int main() {
    Note first{"ab"};
    // 默认拷贝调用字符串成员的拷贝构造。
    Note second = first;
    second.text += 'c';
    std::cout << first.text << " " << second.text << "\n";
}
