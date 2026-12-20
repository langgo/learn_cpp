#include <iostream>

int main() {
    int count{3};
    // 此名字绑定原对象，没有创建第二个整数副本。
    int &alias = count;
    // 赋值修改所绑定对象，引用不会因此改绑。
    alias = 8;
    std::cout << count << "\n";
}
