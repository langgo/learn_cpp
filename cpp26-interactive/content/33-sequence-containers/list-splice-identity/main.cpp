#include <iostream>
#include <iterator>
#include <list>

int main() {
    std::list<int> target{1, 3};
    std::list<int> source{2, 4};
    auto position = source.begin();
    int *address = &*position;
    // 两个容器使用相等的默认分配器，满足这里的单节点转移前提。
    target.splice(std::next(target.begin()), source, position);
    std::cout << "target:";
    for (int value : target) {
        std::cout << ' ' << value;
    }
    std::cout << "\nsource: " << source.front() << '\n';
    std::cout << "same object " << std::boolalpha << (&*position == address) << '\n';
}
