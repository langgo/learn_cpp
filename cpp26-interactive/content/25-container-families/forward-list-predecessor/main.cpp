#include <forward_list>
#include <iostream>
#include <iterator>

int main() {
    std::forward_list<int> chain{2, 3};
    // before_begin 是首元素前的位置，不可解引用，但可作为前驱。
    chain.insert_after(chain.before_begin(), 1);
    std::cout << "insert:";
    for (int value : chain) {
        std::cout << ' ' << value;
    }
    std::cout << '\n';
    chain.erase_after(chain.begin());
    std::cout << "erase:";
    for (int value : chain) {
        std::cout << ' ' << value;
    }
    std::cout << "\ncount " << std::distance(chain.begin(), chain.end()) << '\n';
}
