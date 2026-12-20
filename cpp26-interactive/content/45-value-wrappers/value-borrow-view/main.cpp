#include <functional>
#include <iostream>
#include <span>

int main() {
    int source{10};
    // 值形成副本，引用、reference_wrapper 与 span 都借用原对象。
    int copied = source;
    int &reference = source;
    std::reference_wrapper<int> wrapped = source;
    std::span<int> viewed{&source, 1};
    copied = 20;
    reference = 30;
    wrapped.get() = 40;
    viewed[0] = 50;
    std::cout << copied << ' ' << source << ' ' << wrapped.get() << ' ' << viewed[0]
              << '\n';
}
